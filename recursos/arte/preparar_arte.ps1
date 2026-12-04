# ------------------- MITOMAGIA - PREPARO DA ARTE --- #
# Corta a imagem a partir do centro na proporcao certa, reduz e grava em PNG.
#   cartas: 2:1, 400 x 200 px   -> recursos/arte/cartas/<id>.png
#   herois: 1:1, 256 x 256 px   -> recursos/arte/herois/<personagem>.png
#   capa e logo do README       -> docs/imagens/capa.png (1200 px de largura) e logo.png (512 x 512)
# Os originais (as imagens grandes do Gemini) ficam em arte_originais/, pasta
# ignorada pelo git, com as subpastas cartas/, herois/ e documentacao/.
# Usa so o que o Windows ja tem (System.Drawing); nada a instalar.
#
# Uso, na raiz do repositorio:
#   powershell -ExecutionPolicy Bypass -File recursos/arte/preparar_arte.ps1
#   powershell -ExecutionPolicy Bypass -File recursos/arte/preparar_arte.ps1 -Somente N1,Zeus
# Depois: no Qt Creator, Build -> Run CMake, e compile.

param(
    [string[]]$Somente = @(),
    [string]$Originais = "arte_originais",
    [string]$Destino = "recursos/arte",
    [string]$DestinoDocs = "docs/imagens"
)

Add-Type -AssemblyName System.Drawing

# O System.Drawing usa caminhos absolutos (a pasta atual do .NET nao segue o cd do PowerShell)
$raiz = (Get-Location).Path
if (-not [System.IO.Path]::IsPathRooted($Originais)) { $Originais = Join-Path $raiz $Originais }
if (-not [System.IO.Path]::IsPathRooted($Destino)) { $Destino = Join-Path $raiz $Destino }
if (-not [System.IO.Path]::IsPathRooted($DestinoDocs)) { $DestinoDocs = Join-Path $raiz $DestinoDocs }

$LARGURA_CARTA = 400
$ALTURA_CARTA = 200
$LADO_HEROI = 256
$LARGURA_CAPA = 1200
$LADO_LOGO = 512
$LIMITE_KB = 200
$EXTENSOES = @(".png", ".jpg", ".jpeg")

# ------------------- CORTE NO CENTRO E REDUCAO --- #

function Converter-Imagem([string]$origem, [string]$destino, [int]$largura, [int]$altura) {
    $imagem = [System.Drawing.Image]::FromFile($origem)
    $razao = $largura / $altura
    if ($imagem.Width / $imagem.Height -gt $razao) {
        $corteAltura = $imagem.Height
        $corteLargura = [int][math]::Round($imagem.Height * $razao)
    } else {
        $corteLargura = $imagem.Width
        $corteAltura = [int][math]::Round($imagem.Width / $razao)
    }
    $x = [int][math]::Floor(($imagem.Width - $corteLargura) / 2)
    $y = [int][math]::Floor(($imagem.Height - $corteAltura) / 2)

    # 24 bits (RGB, sem transparencia): os originais sao JPEG, e o PNG fica menor
    $saida = New-Object System.Drawing.Bitmap $largura, $altura, ([System.Drawing.Imaging.PixelFormat]::Format24bppRgb)
    $pintor = [System.Drawing.Graphics]::FromImage($saida)
    $pintor.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
    $pintor.PixelOffsetMode = [System.Drawing.Drawing2D.PixelOffsetMode]::HighQuality
    $pintor.CompositingQuality = [System.Drawing.Drawing2D.CompositingQuality]::HighQuality
    $atributos = New-Object System.Drawing.Imaging.ImageAttributes
    $atributos.SetWrapMode([System.Drawing.Drawing2D.WrapMode]::TileFlipXY)
    $area = New-Object System.Drawing.Rectangle 0, 0, $largura, $altura
    $pintor.DrawImage($imagem, $area, $x, $y, $corteLargura, $corteAltura,
                      [System.Drawing.GraphicsUnit]::Pixel, $atributos)
    $saida.Save($destino, [System.Drawing.Imaging.ImageFormat]::Png)

    $atributos.Dispose()
    $pintor.Dispose()
    $saida.Dispose()
    $imagem.Dispose()

    $kb = [math]::Round((Get-Item -LiteralPath $destino).Length / 1KB)
    $aviso = if ($kb -gt $LIMITE_KB) { "  ACIMA DE $LIMITE_KB KB" } else { "" }
    "{0,-45} {1}x{2}  {3,4} KB{4}" -f $destino, $largura, $altura, $kb, $aviso
}

function Achar-Original([string]$pasta, [string]$nome) {
    foreach ($extensao in $EXTENSOES) {
        $caminho = Join-Path $pasta ($nome + $extensao)
        if (Test-Path -LiteralPath $caminho) {
            return $caminho
        }
    }
    return $null
}

# ------------------- LISTAS (IGUAIS AO GUIA DA ARTE) --- #

$cartas = "N1","N2","N3","N4","N5","D1","D2","D3","D4","D5","S1","S2","S3","S4","S5","T1","T2","T3","T4","T5"
$herois = Get-Content (Join-Path $raiz "dados/herois.txt") -Encoding UTF8 |
          Where-Object { $_ -like "PERSONAGEM;*" } |
          ForEach-Object { $_.Split(";")[1] }

$faltando = @()
foreach ($id in $cartas) {
    if ($Somente.Count -gt 0 -and $Somente -notcontains $id) { continue }
    $original = Achar-Original (Join-Path $Originais "cartas") $id
    if ($null -eq $original) { $faltando += "cartas/$id"; continue }
    Converter-Imagem $original (Join-Path $Destino "cartas/$id.png") $LARGURA_CARTA $ALTURA_CARTA
}
foreach ($nome in $herois) {
    if ($Somente.Count -gt 0 -and $Somente -notcontains $nome) { continue }
    $original = Achar-Original (Join-Path $Originais "herois") $nome
    if ($null -eq $original) { $faltando += "herois/$nome"; continue }
    Converter-Imagem $original (Join-Path $Destino "herois/$nome.png") $LADO_HEROI $LADO_HEROI
}
# Capa e logo do README: a capa mantem a proporcao original (sem corte)
if ($Somente.Count -eq 0 -or $Somente -contains "capa") {
    $original = Achar-Original (Join-Path $Originais "documentacao") "Capa"
    if ($null -eq $original) { $faltando += "documentacao/Capa" } else {
        $imagem = [System.Drawing.Image]::FromFile($original)
        $alturaCapa = [int][math]::Round($LARGURA_CAPA * $imagem.Height / $imagem.Width)
        $imagem.Dispose()
        Converter-Imagem $original (Join-Path $DestinoDocs "capa.png") $LARGURA_CAPA $alturaCapa
    }
}
if ($Somente.Count -eq 0 -or $Somente -contains "logo") {
    $original = Achar-Original (Join-Path $Originais "documentacao") "Logo"
    if ($null -eq $original) { $faltando += "documentacao/Logo" } else {
        Converter-Imagem $original (Join-Path $DestinoDocs "logo.png") $LADO_LOGO $LADO_LOGO
    }
}
if ($faltando.Count -gt 0) {
    "Sem original em ${Originais}: " + ($faltando -join ", ")
}
