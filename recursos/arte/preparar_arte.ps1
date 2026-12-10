# ------------------- MITOMAGIA - PREPARO DA ARTE --- #
# Corta a imagem a partir do centro na proporcao certa, reduz e grava em PNG.
#   cartas: 2:1, 400 x 200 px   -> recursos/arte/cartas/<id>.png
#   herois: 1:1, 256 x 256 px   -> recursos/arte/herois/<personagem>.png
#   fundos: proporcao original, ate 1920 px de largura, JPG com menos de 500 KB
#           -> recursos/arte/fundos/olimpo.jpg e mesa.jpg (sem corte: o jogo corta na tela)
#   capa e logo do README       -> docs/imagens/capa.png (1200 px de largura) e logo.png (512 x 512)
# Os originais (as imagens grandes do Gemini) ficam em arte_originais/, pasta
# ignorada pelo git, com as subpastas cartas/, herois/, fundos/ e documentacao/.
# Usa so o que o Windows ja tem (System.Drawing); nada a instalar.
#
# Uso, na raiz do repositorio:
#   powershell -ExecutionPolicy Bypass -File recursos/arte/preparar_arte.ps1
#   powershell -ExecutionPolicy Bypass -File recursos/arte/preparar_arte.ps1 -Somente N1,Zeus
#   powershell -ExecutionPolicy Bypass -File recursos/arte/preparar_arte.ps1 -Somente olimpo,mesa
# Depois: no Qt Creator, Build -> Run CMake, e compile.

param(
    [string[]]$Somente = @(),
    [string]$Originais = "arte_originais",
    [string]$Destino = "recursos/arte",
    [string]$DestinoDocs = "docs/imagens"
)

Add-Type -AssemblyName System.Drawing

# Com -File, o PowerShell entrega "-Somente N1,Zeus" como um texto so: separa nas virgulas
$Somente = @($Somente | ForEach-Object { $_.Split(",") } | Where-Object { $_ -ne "" })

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
$LARGURA_MAXIMA_FUNDO = 1920
$LIMITE_KB_FUNDO = 500
$QUALIDADES_JPEG = @(90, 85, 80, 75, 70, 65, 60)
$EXTENSOES = @(".png", ".jpg", ".jpeg")
# Originais que o Gemini entregou com moldura preta e margem clara: quanto tirar de
# cada lado antes do corte, em fracao da largura (a moldura da T4 e da T5 vai ate 3,2%)
$MARGENS = @{ "T4" = 0.035; "T5" = 0.035 }

# ------------------- CORTE NO CENTRO E REDUCAO --- #

function Converter-Imagem([string]$origem, [string]$destino, [int]$largura, [int]$altura, [double]$margem = 0.0) {
    $imagem = [System.Drawing.Image]::FromFile($origem)
    $razao = $largura / $altura
    # As medidas saem da propria imagem: o original pode ter qualquer tamanho
    $borda = [int][math]::Round($imagem.Width * $margem)
    $larguraUtil = $imagem.Width - 2 * $borda
    $alturaUtil = $imagem.Height - 2 * $borda
    if ($larguraUtil / $alturaUtil -gt $razao) {
        $corteAltura = $alturaUtil
        $corteLargura = [int][math]::Round($alturaUtil * $razao)
    } else {
        $corteLargura = $larguraUtil
        $corteAltura = [int][math]::Round($larguraUtil / $razao)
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

# ------------------- FUNDOS EM JPG --- #
# Mantem a proporcao (o jogo faz o corte "cobrir" conforme o tamanho da janela)
# e so reduz se passar da largura maxima. Grava em JPG, baixando a qualidade
# ate o arquivo ficar abaixo do limite.

function Converter-Fundo([string]$origem, [string]$destino) {
    $imagem = [System.Drawing.Image]::FromFile($origem)
    $largura = [math]::Min($imagem.Width, $LARGURA_MAXIMA_FUNDO)
    $altura = [int][math]::Round($largura * $imagem.Height / $imagem.Width)

    $saida = New-Object System.Drawing.Bitmap $largura, $altura, ([System.Drawing.Imaging.PixelFormat]::Format24bppRgb)
    $pintor = [System.Drawing.Graphics]::FromImage($saida)
    $pintor.InterpolationMode = [System.Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
    $pintor.PixelOffsetMode = [System.Drawing.Drawing2D.PixelOffsetMode]::HighQuality
    $pintor.CompositingQuality = [System.Drawing.Drawing2D.CompositingQuality]::HighQuality
    $atributos = New-Object System.Drawing.Imaging.ImageAttributes
    $atributos.SetWrapMode([System.Drawing.Drawing2D.WrapMode]::TileFlipXY)
    $area = New-Object System.Drawing.Rectangle 0, 0, $largura, $altura
    $pintor.DrawImage($imagem, $area, 0, 0, $imagem.Width, $imagem.Height,
                      [System.Drawing.GraphicsUnit]::Pixel, $atributos)

    $codificador = [System.Drawing.Imaging.ImageCodecInfo]::GetImageEncoders() |
                   Where-Object { $_.MimeType -eq "image/jpeg" }
    $parametros = New-Object System.Drawing.Imaging.EncoderParameters 1
    foreach ($qualidade in $QUALIDADES_JPEG) {
        $parametros.Param[0] = New-Object System.Drawing.Imaging.EncoderParameter ([System.Drawing.Imaging.Encoder]::Quality), ([long]$qualidade)
        $saida.Save($destino, $codificador, $parametros)
        $kb = [math]::Round((Get-Item -LiteralPath $destino).Length / 1KB)
        if ($kb -lt $LIMITE_KB_FUNDO) { break }
    }

    $parametros.Dispose()
    $atributos.Dispose()
    $pintor.Dispose()
    $saida.Dispose()
    $imagem.Dispose()

    $aviso = if ($kb -ge $LIMITE_KB_FUNDO) { "  ACIMA DE $LIMITE_KB_FUNDO KB" } else { "" }
    "{0,-45} {1}x{2}  {3,4} KB  (qualidade {4}){5}" -f $destino, $largura, $altura, $kb, $qualidade, $aviso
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

# ------------------- LISTAS (LIDAS DE dados/) --- #

$fundos = "olimpo","mesa"
# As ids e os personagens saem dos arquivos de dados: carta nova no cartas.txt entra aqui sozinha
$cartas = Get-Content (Join-Path $raiz "dados/cartas.txt") -Encoding UTF8 |
          Where-Object { $_ -match "^[^#;]+;" } |
          ForEach-Object { $_.Split(";")[0].Trim() }
$herois = Get-Content (Join-Path $raiz "dados/herois.txt") -Encoding UTF8 |
          Where-Object { $_ -like "PERSONAGEM;*" } |
          ForEach-Object { $_.Split(";")[1] }

$faltando = @()
foreach ($id in $cartas) {
    if ($Somente.Count -gt 0 -and $Somente -notcontains $id) { continue }
    $original = Achar-Original (Join-Path $Originais "cartas") $id
    if ($null -eq $original) { $faltando += "cartas/$id"; continue }
    $margem = if ($MARGENS.ContainsKey($id)) { $MARGENS[$id] } else { 0.0 }
    Converter-Imagem $original (Join-Path $Destino "cartas/$id.png") $LARGURA_CARTA $ALTURA_CARTA $margem
}
foreach ($nome in $herois) {
    if ($Somente.Count -gt 0 -and $Somente -notcontains $nome) { continue }
    $original = Achar-Original (Join-Path $Originais "herois") $nome
    if ($null -eq $original) { $faltando += "herois/$nome"; continue }
    Converter-Imagem $original (Join-Path $Destino "herois/$nome.png") $LADO_HEROI $LADO_HEROI
}
foreach ($nome in $fundos) {
    if ($Somente.Count -gt 0 -and $Somente -notcontains $nome) { continue }
    $original = Achar-Original (Join-Path $Originais "fundos") $nome
    if ($null -eq $original) { $faltando += "fundos/$nome"; continue }
    $pasta = Join-Path $Destino "fundos"
    if (-not (Test-Path -LiteralPath $pasta)) { New-Item -ItemType Directory -Path $pasta | Out-Null }
    Converter-Fundo $original (Join-Path $pasta "$nome.jpg")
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
