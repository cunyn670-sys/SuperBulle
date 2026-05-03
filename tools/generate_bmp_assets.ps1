$ErrorActionPreference = "Stop"

Add-Type -AssemblyName System.Drawing

$root = Split-Path -Parent $PSScriptRoot

function Join-Root([string] $relativePath) {
    return Join-Path $root $relativePath
}

function Ensure-Directory([string] $relativePath) {
    New-Item -ItemType Directory -Force -Path (Join-Root $relativePath) | Out-Null
}

function Save-Bmp([string] $relativePath, [int] $width, [int] $height, [scriptblock] $draw) {
    $path = Join-Root $relativePath
    $bitmap = New-Object System.Drawing.Bitmap($width, $height, [System.Drawing.Imaging.PixelFormat]::Format24bppRgb)
    $graphics = [System.Drawing.Graphics]::FromImage($bitmap)
    $graphics.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::None
    $graphics.Clear([System.Drawing.Color]::Magenta)

    & $draw $graphics $width $height

    $bitmap.Save($path, [System.Drawing.Imaging.ImageFormat]::Bmp)
    $graphics.Dispose()
    $bitmap.Dispose()
}

function Brush([int] $r, [int] $g, [int] $b) {
    return New-Object System.Drawing.SolidBrush([System.Drawing.Color]::FromArgb($r, $g, $b))
}

function Pen([int] $r, [int] $g, [int] $b, [int] $size) {
    return New-Object System.Drawing.Pen([System.Drawing.Color]::FromArgb($r, $g, $b), $size)
}

Ensure-Directory "assets/fonds"
Ensure-Directory "assets/vaisseau"
Ensure-Directory "assets/projectiles"
Ensure-Directory "assets/items"
Ensure-Directory "assets/planetes"

Copy-Item -Force (Join-Root "fond.bmp") (Join-Root "assets/fonds/fond_menu.bmp")
for ($i = 1; $i -le 5; $i++) {
    Copy-Item -Force (Join-Root "fond$i.bmp") (Join-Root "assets/fonds/fond$i.bmp")
}

Save-Bmp "assets/vaisseau/vaisseau.bmp" 60 38 {
    param($g, $w, $h)

    $white = Brush 235 245 255
    $cyan = Brush 40 220 255
    $pink = Brush 255 80 160
    $yellow = Brush 255 200 60
    $cockpit = Brush 255 245 140
    $flameA = Brush 255 170 0
    $flameB = Brush 255 100 0
    $outline = Pen 255 255 255 1

    $g.FillPolygon($white, @(
        [System.Drawing.Point]::new(30, 1),
        [System.Drawing.Point]::new(12, 30),
        [System.Drawing.Point]::new(48, 30)
    ))
    $g.FillPolygon($cyan, @(
        [System.Drawing.Point]::new(30, 9),
        [System.Drawing.Point]::new(22, 28),
        [System.Drawing.Point]::new(38, 28)
    ))
    $g.FillRectangle($pink, 22, 14, 16, 17)
    $g.FillPolygon($yellow, @(
        [System.Drawing.Point]::new(8, 29),
        [System.Drawing.Point]::new(22, 20),
        [System.Drawing.Point]::new(25, 33)
    ))
    $g.FillPolygon($yellow, @(
        [System.Drawing.Point]::new(52, 29),
        [System.Drawing.Point]::new(38, 20),
        [System.Drawing.Point]::new(35, 33)
    ))
    $g.FillEllipse($cockpit, 20, 10, 20, 12)
    $g.DrawEllipse($outline, 20, 10, 20, 12)
    $g.FillPolygon($flameA, @(
        [System.Drawing.Point]::new(20, 37),
        [System.Drawing.Point]::new(27, 24),
        [System.Drawing.Point]::new(29, 37)
    ))
    $g.FillPolygon($flameB, @(
        [System.Drawing.Point]::new(31, 37),
        [System.Drawing.Point]::new(33, 24),
        [System.Drawing.Point]::new(40, 37)
    ))
}

Save-Bmp "assets/projectiles/projectile_normal.bmp" 8 24 {
    param($g, $w, $h)

    $outer = Brush 255 80 80
    $inner = Brush 255 220 120
    $g.FillRectangle($outer, 2, 0, 4, 23)
    $g.FillRectangle($inner, 3, 3, 2, 20)
}

Save-Bmp "assets/projectiles/projectile_large.bmp" 38 16 {
    param($g, $w, $h)

    $outer = Brush 80 245 255
    $inner = Brush 255 255 255
    $core = Brush 120 255 180
    $g.FillRectangle($outer, 0, 2, 38, 12)
    $g.FillRectangle($inner, 3, 5, 32, 6)
    $g.FillRectangle($core, 8, 7, 22, 2)
}

Save-Bmp "assets/items/tir_large.bmp" 34 26 {
    param($g, $w, $h)

    $shadow = Brush 35 45 80
    $gold = Brush 255 215 70
    $light = Brush 255 250 170
    $ink = Brush 35 45 80
    $outline = Pen 255 255 255 1
    $font = New-Object System.Drawing.Font("Arial", 8, [System.Drawing.FontStyle]::Bold)

    $g.FillRectangle($shadow, 4, 7, 25, 16)
    $g.FillEllipse($gold, 4, 0, 26, 26)
    $g.FillEllipse($light, 9, 5, 9, 9)
    $g.DrawEllipse($outline, 4, 0, 26, 26)
    $g.DrawString("XL", $font, $ink, 10, 8)
    $font.Dispose()
}

function Save-Planet([string] $path, [int] $r, [int] $gColor, [int] $b) {
    Save-Bmp $path 96 96 {
        param($graphics, $w, $h)

        $main = Brush $r $gColor $b
        $light = Brush ([Math]::Min(255, [int](($r + 255) / 2))) ([Math]::Min(255, [int](($gColor + 255) / 2))) ([Math]::Min(255, [int](($b + 255) / 2)))
        $ring = Pen 255 230 170 3
        $shine = Brush 255 255 255
        $outline = Pen 255 255 255 2

        $graphics.FillEllipse($main, 8, 8, 80, 80)
        $graphics.FillEllipse($light, 20, 18, 34, 30)
        $graphics.DrawEllipse($ring, 2, 45, 92, 20)
        $graphics.DrawLine($ring, 24, 58, 72, 64)
        $graphics.DrawEllipse($outline, 8, 8, 80, 80)
        $graphics.FillEllipse($shine, 28, 26, 14, 14)
    }
}

Save-Planet "assets/planetes/planete_rouge.bmp" 255 120 90
Save-Planet "assets/planetes/planete_bleue.bmp" 90 230 255
Save-Planet "assets/planetes/planete_violette.bmp" 180 120 255
