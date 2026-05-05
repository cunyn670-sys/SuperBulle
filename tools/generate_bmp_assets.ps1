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

function BrushA([int] $a, [int] $r, [int] $g, [int] $b) {
    return New-Object System.Drawing.SolidBrush([System.Drawing.Color]::FromArgb($a, $r, $g, $b))
}

function ColorRgb([int] $r, [int] $g, [int] $b) {
    return [System.Drawing.Color]::FromArgb($r, $g, $b)
}

function Draw-Starfield($graphics, [int] $width, [int] $height, [int] $seed) {
    $random = New-Object System.Random($seed)
    $white = Brush 235 245 255
    $blue = Brush 120 190 255
    $gold = Brush 255 220 130

    for ($i = 0; $i -lt 360; $i++) {
        $x = $random.Next(0, $width)
        $y = $random.Next(0, $height)
        $size = if ($i % 17 -eq 0) { 3 } else { 1 + $random.Next(0, 2) }
        $brush = if ($i % 11 -eq 0) { $gold } elseif ($i % 5 -eq 0) { $blue } else { $white }
        $graphics.FillRectangle($brush, $x, $y, $size, $size)
        if ($i % 23 -eq 0) {
            $graphics.FillRectangle($brush, $x - 2, $y, 5, 1)
            $graphics.FillRectangle($brush, $x, $y - 2, 1, 5)
        }
    }
}

function Save-Background([string] $path, [int] $seed, [int] $mode) {
    Save-Bmp $path 1280 720 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $random = New-Object System.Random($seed)
        $gradient = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(0, 0, $w, $h)),
            (ColorRgb 3 4 18),
            (ColorRgb 2 2 8),
            90
        )
        $g.FillRectangle($gradient, 0, 0, $w, $h)

        $nebulaMain = BrushA 78 (40 + $mode * 18) (70 + $mode * 22) (125 + $mode * 18)
        $nebulaWarm = BrushA 54 (150 + $mode * 18) (65 + $mode * 15) (85 + $mode * 12)
        $nebulaCold = BrushA 50 45 (120 + $mode * 20) (190 + $mode * 8)
        for ($i = 0; $i -lt 9; $i++) {
            $g.FillEllipse($nebulaMain, -70 + $random.Next(0, 620), 20 + $random.Next(0, 340),
                           260 + $random.Next(0, 170), 85 + $random.Next(0, 95))
        }
        for ($i = 0; $i -lt 4; $i++) {
            $g.FillEllipse($nebulaWarm, 45 + $random.Next(0, 470), 50 + $random.Next(0, 320),
                           180 + $random.Next(0, 130), 55 + $random.Next(0, 90))
            $g.FillEllipse($nebulaCold, -20 + $random.Next(0, 580), 35 + $random.Next(0, 360),
                           160 + $random.Next(0, 150), 45 + $random.Next(0, 80))
        }

        $station = Brush 36 40 54
        $stationShade = Brush 18 22 34
        $stationLight = Pen 90 210 255 2
        $stationLine = Pen 95 105 128 1
        $redLaser = Pen 255 50 45 2
        $blueLaser = Pen 70 220 255 2
        $moon = Brush 176 178 170
        $moonShade = BrushA 100 55 58 72
        $sun = Brush 255 210 110
        $orange = Brush 255 120 70
        $planetBlue = Brush 80 155 225
        $planetDark = BrushA 120 8 10 20

        Draw-Starfield $g $w $h $seed

        if ($mode -eq 0) {
            $g.FillEllipse($sun, 80, 75, 70, 70)
            $g.FillEllipse((BrushA 45 255 210 110), 48, 43, 135, 135)
            $g.FillEllipse($orange, 148, 115, 34, 34)
            $g.FillEllipse((BrushA 80 90 40 25), 158, 125, 17, 17)
            $g.FillPolygon($station, @(
                [System.Drawing.Point]::new(0, 520),
                [System.Drawing.Point]::new($w, 468),
                [System.Drawing.Point]::new($w, $h),
                [System.Drawing.Point]::new(0, $h)
            ))
            $g.FillPolygon($stationShade, @(
                [System.Drawing.Point]::new(0, 570),
                [System.Drawing.Point]::new($w, 535),
                [System.Drawing.Point]::new($w, $h),
                [System.Drawing.Point]::new(0, $h)
            ))
            for ($x = 0; $x -lt $w; $x += 64) {
                $g.DrawLine($stationLight, $x, 546, $x + 58, 541)
                $g.DrawLine($stationLine, $x, 528, $x + 110, $h)
            }
        }
        elseif ($mode -eq 1) {
            $g.FillEllipse($moon, $w - 315, 72, 190, 190)
            $g.FillEllipse($moonShade, $w - 275, 112, 122, 122)
            $g.DrawArc((Pen 130 140 160 3), $w - 405, 35, 310, 310, 195, 130)
            $g.DrawArc((Pen 230 235 220 1), $w - 312, 76, 188, 188, 205, 120)
            for ($i = 0; $i -lt 8; $i++) {
                $g.DrawLine($blueLaser, 120 + $i * 48, $h - 110, 250 + $i * 62, 150)
            }
        }
        elseif ($mode -eq 2) {
            for ($i = 0; $i -lt 16; $i++) {
                $x = 30 + $i * 78
                $y = 80 + (($i * 47) % 300)
                $g.FillEllipse((Brush 105 96 88), $x, $y, 38 + ($i % 3) * 12, 26 + ($i % 2) * 12)
                $g.FillEllipse((BrushA 90 210 200 175), $x + 5, $y + 5, 13, 8)
            }
            $g.DrawArc((Pen 210 190 155 2), 34, 86, $w - 90, 420, 185, 90)
            $g.DrawLine($redLaser, $w - 260, 60, 560, 420)
            $g.DrawLine($blueLaser, 120, 120, 410, 390)
        }
        else {
            $centerX = [int]($w / 2)
            $g.FillEllipse($planetBlue, 92, 68, 168, 168)
            $g.FillEllipse($planetDark, 145, 87, 96, 130)
            $g.DrawArc((Pen 165 230 255 3), 66, 128, 222, 58, 350, 170)
            $g.FillPolygon((Brush 50 55 72), @(
                [System.Drawing.Point]::new($centerX - 150, 40),
                [System.Drawing.Point]::new($centerX + 150, 40),
                [System.Drawing.Point]::new($centerX + 320, 170),
                [System.Drawing.Point]::new($centerX - 320, 170)
            ))
            $g.FillRectangle((Brush 28 30 40), $centerX - 260, 170, 520, 270)
            for ($x = $centerX - 235; $x -lt $centerX + 245; $x += 42) {
                $g.DrawLine($stationLight, $x, 180, $x + 20, 420)
            }
            $g.DrawLine($redLaser, $centerX + 220, 95, $centerX, 330)
        }

        $g.DrawLine((Pen 255 255 255 1), 0, $h - 202, $w, $h - 254)
        $gradient.Dispose()
    }
}

function Save-ChapterBackground([string] $path, [int] $seed, [int] $theme, [int] $variant) {
    Save-Bmp $path 1280 720 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $random = New-Object System.Random($seed)
        $centerX = [int]($w / 2)
        $centerY = [int]($h / 2)
        $deepA = if ($theme -eq 0) { ColorRgb 2 8 32 } elseif ($theme -eq 1) { ColorRgb 13 4 31 } else { ColorRgb 20 8 4 }
        $deepB = if ($theme -eq 0) { ColorRgb 0 1 9 } elseif ($theme -eq 1) { ColorRgb 5 1 14 } else { ColorRgb 3 1 1 }
        $gradient = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(0, 0, $w, $h)),
            $deepA,
            $deepB,
            90
        )
        $g.FillRectangle($gradient, 0, 0, $w, $h)
        Draw-Starfield $g $w $h $seed

        if ($theme -eq 0) {
            $nebula = BrushA 52 35 125 255
            $nebulaSoft = BrushA 34 85 220 255
            $core = BrushA 205 225 245 255
            $armA = Pen 88 185 255 3
            $armB = Pen 180 235 255 2
            $cx = $centerX - 190 + $variant * 38
            $cy = 255 + ($variant % 2) * 42

            for ($i = 0; $i -lt 12; $i++) {
                $g.FillEllipse($nebula, $cx - 430 + $random.Next(0, 420), $cy - 170 + $random.Next(0, 260),
                               330 + $random.Next(0, 240), 90 + $random.Next(0, 130))
                $g.FillEllipse($nebulaSoft, $cx - 380 + $random.Next(0, 460), $cy - 140 + $random.Next(0, 250),
                               210 + $random.Next(0, 190), 65 + $random.Next(0, 105))
            }
            $g.FillEllipse($core, $cx - 42, $cy - 42, 84, 84)
            for ($i = 0; $i -lt 8; $i++) {
                $rect = [System.Drawing.Rectangle]::new($cx - 355 + $i * 18, $cy - 155 + $i * 12, 720 - $i * 34, 310 - $i * 18)
                $g.DrawArc($(if ($i % 2 -eq 0) { $armA } else { $armB }), $rect, 195 + $i * 7, 145)
                $g.DrawArc($(if ($i % 2 -eq 0) { $armB } else { $armA }), $rect, 15 + $i * 6, 145)
            }
            $g.FillEllipse((BrushA 76 170 230 255), $w - 250, 78 + $variant * 12, 138, 138)
            $g.DrawArc((Pen 170 225 255 3), $w - 286, 130 + $variant * 12, 214, 44, 350, 185)
        }
        elseif ($theme -eq 1) {
            $violet = BrushA 60 155 80 255
            $pink = BrushA 54 255 75 190
            $cyan = BrushA 38 80 235 255
            $ring = Pen 245 200 255 4
            $planet = Brush 120 80 210
            $shade = BrushA 110 25 18 55

            for ($i = 0; $i -lt 17; $i++) {
                $g.FillEllipse($violet, -80 + $random.Next(0, $w - 120), 70 + $random.Next(0, 420),
                               260 + $random.Next(0, 260), 90 + $random.Next(0, 170))
                if ($i % 2 -eq 0) {
                    $g.FillEllipse($pink, 60 + $random.Next(0, $w - 240), 120 + $random.Next(0, 350),
                                   220 + $random.Next(0, 250), 80 + $random.Next(0, 150))
                }
                if ($i % 3 -eq 0) {
                    $g.FillEllipse($cyan, 40 + $random.Next(0, $w - 280), 90 + $random.Next(0, 430),
                                   160 + $random.Next(0, 190), 55 + $random.Next(0, 115))
                }
            }
            $px = 110 + $variant * 24
            $py = 92 + ($variant % 2) * 36
            $g.FillEllipse($planet, $px, $py, 190, 190)
            $g.FillEllipse($shade, $px + 66, $py + 22, 104, 145)
            $g.DrawArc($ring, $px - 38, $py + 78, 270, 58, 350, 185)
            $g.DrawArc((Pen 95 65 145 5), $px - 38, $py + 82, 270, 54, 170, 180)
        }
        else {
            $gold = BrushA 50 255 180 70
            $red = BrushA 40 255 70 70
            $black = Brush 0 0 2
            $diskA = Pen 255 195 80 5
            $diskB = Pen 255 95 70 3
            $cx = $centerX + 90 - $variant * 22
            $cy = 250 + ($variant % 3) * 24

            for ($i = 0; $i -lt 12; $i++) {
                $g.FillEllipse($gold, -40 + $random.Next(0, $w - 120), 80 + $random.Next(0, 420),
                               260 + $random.Next(0, 280), 70 + $random.Next(0, 130))
                $g.FillEllipse($red, 80 + $random.Next(0, $w - 240), 160 + $random.Next(0, 360),
                               180 + $random.Next(0, 240), 60 + $random.Next(0, 110))
            }
            for ($i = 0; $i -lt 13; $i++) {
                $sx = $random.Next(0, $w)
                $sy = $random.Next(40, $h - 80)
                $g.DrawLine((Pen 255 220 145 1), $sx, $sy, $sx + 80 + $variant * 12, $sy + 18)
            }
            $g.FillEllipse($black, $cx - 72, $cy - 72, 144, 144)
            $g.DrawArc($diskA, $cx - 170, $cy - 50, 340, 100, 350, 190)
            $g.DrawArc($diskB, $cx - 210, $cy - 72, 420, 145, 8, 165)
            $g.DrawEllipse((Pen 255 235 180 2), $cx - 78, $cy - 78, 156, 156)
        }

        $gradient.Dispose()
    }
}

Ensure-Directory "assets/fonds"
Ensure-Directory "assets/vaisseau"
Ensure-Directory "assets/projectiles"
Ensure-Directory "assets/items"
Ensure-Directory "assets/planetes"
Ensure-Directory "assets/boss"
Ensure-Directory "assets/effects"

Save-ChapterBackground "assets/fonds/fond_menu.bmp" 900 0 4
for ($i = 1; $i -le 15; $i++) {
    $theme = [int](($i - 1) / 5)
    $variant = ($i - 1) % 5
    Save-ChapterBackground "assets/fonds/fond$i.bmp" (1000 + $i * 37) $theme $variant
}

Save-Bmp "assets/vaisseau/vaisseau.bmp" 192 120 {
    param($g, $w, $h)

    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.ScaleTransform(2.0, 2.0)
    $body = Brush 38 52 78
    $shadow = Brush 10 16 28
    $panel = Brush 95 150 190
    $blue = Brush 60 230 255
    $orange = Brush 255 150 55
    $outline = Pen 145 230 255 2
    $white = Pen 245 250 255 1

    $g.FillPolygon($body, @(
        [System.Drawing.Point]::new(48, 2),
        [System.Drawing.Point]::new(12, 49),
        [System.Drawing.Point]::new(37, 42),
        [System.Drawing.Point]::new(48, 54),
        [System.Drawing.Point]::new(59, 42),
        [System.Drawing.Point]::new(84, 49)
    ))
    $g.FillPolygon($shadow, @(
        [System.Drawing.Point]::new(48, 10),
        [System.Drawing.Point]::new(34, 41),
        [System.Drawing.Point]::new(62, 41)
    ))
    $g.FillPolygon((Brush 70 92 132), @(
        [System.Drawing.Point]::new(15, 48),
        [System.Drawing.Point]::new(38, 31),
        [System.Drawing.Point]::new(32, 47)
    ))
    $g.FillPolygon((Brush 70 92 132), @(
        [System.Drawing.Point]::new(81, 48),
        [System.Drawing.Point]::new(58, 31),
        [System.Drawing.Point]::new(64, 47)
    ))
    $g.FillEllipse($blue, 37, 13, 22, 14)
    $g.DrawEllipse($white, 37, 13, 22, 14)
    $g.FillRectangle($panel, 29, 36, 38, 8)
    $g.DrawPolygon($outline, @(
        [System.Drawing.Point]::new(48, 2),
        [System.Drawing.Point]::new(12, 49),
        [System.Drawing.Point]::new(37, 42),
        [System.Drawing.Point]::new(48, 54),
        [System.Drawing.Point]::new(59, 42),
        [System.Drawing.Point]::new(84, 49)
    ))
    $g.FillPolygon($orange, @(
        [System.Drawing.Point]::new(35, 59),
        [System.Drawing.Point]::new(43, 43),
        [System.Drawing.Point]::new(46, 59)
    ))
    $g.FillPolygon($orange, @(
        [System.Drawing.Point]::new(50, 59),
        [System.Drawing.Point]::new(53, 43),
        [System.Drawing.Point]::new(61, 59)
    ))
    $g.DrawLine($outline, 30, 46, 66, 46)
    $g.DrawLine((Pen 255 235 135 1), 39, 55, 43, 59)
    $g.DrawLine((Pen 255 235 135 1), 57, 55, 53, 59)
}

Save-Bmp "assets/projectiles/projectile_normal.bmp" 24 72 {
    param($g, $w, $h)

    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.ScaleTransform(2.4, 2.4)
    $outer = Brush 70 220 255
    $inner = Brush 255 255 255
    $g.FillRectangle($outer, 2, 1, 6, 28)
    $g.FillRectangle($inner, 4, 4, 2, 22)
}

Save-Bmp "assets/projectiles/projectile_large.bmp" 108 40 {
    param($g, $w, $h)

    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.ScaleTransform(2.0, 2.0)
    $outer = Brush 70 220 255
    $inner = Brush 255 255 255
    $core = Brush 255 230 120
    $g.FillEllipse($outer, 0, 1, 54, 18)
    $g.FillEllipse($inner, 4, 5, 46, 10)
    $g.FillRectangle($core, 10, 9, 34, 2)
}

Save-Bmp "assets/projectiles/projectile_boss.bmp" 40 104 {
    param($g, $w, $h)

    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $g.ScaleTransform(4.0, 4.0)
    $outer = Brush 255 45 40
    $inner = Brush 255 220 220
    $g.FillEllipse($outer, 1, 0, 8, 25)
    $g.FillRectangle($inner, 4, 3, 2, 19)
}

Save-Bmp "assets/items/tir_large.bmp" 44 34 {
    param($g, $w, $h)

    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $case = Brush 45 50 70
    $gold = Brush 255 220 80
    $light = Brush 255 250 175
    $ink = Brush 30 35 55
    $outline = Pen 255 255 255 1
    $font = New-Object System.Drawing.Font("Arial", 10, [System.Drawing.FontStyle]::Bold)

    $g.FillRectangle($case, 5, 10, 34, 19)
    $g.FillEllipse($gold, 5, 1, 32, 32)
    $g.FillEllipse($light, 12, 7, 11, 11)
    $g.DrawEllipse($outline, 5, 1, 32, 32)
    $g.DrawString("XL", $font, $ink, 12, 10)
    $font.Dispose()
}

Save-Bmp "assets/items/coeur.bmp" 34 32 {
    param($g, $w, $h)

    $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
    $red = Brush 255 55 85
    $dark = Brush 150 20 45
    $shine = Brush 255 205 220
    $outline = Pen 255 255 255 1

    $g.FillEllipse($dark, 5, 4, 14, 14)
    $g.FillEllipse($dark, 16, 4, 14, 14)
    $g.FillPolygon($dark, @(
        [System.Drawing.Point]::new(3, 13),
        [System.Drawing.Point]::new(31, 13),
        [System.Drawing.Point]::new(17, 31)
    ))
    $g.FillEllipse($red, 6, 3, 13, 13)
    $g.FillEllipse($red, 16, 3, 13, 13)
    $g.FillPolygon($red, @(
        [System.Drawing.Point]::new(4, 12),
        [System.Drawing.Point]::new(30, 12),
        [System.Drawing.Point]::new(17, 30)
    ))
    $g.FillEllipse($shine, 10, 7, 6, 5)
    $g.DrawLine($outline, 4, 12, 17, 30)
    $g.DrawLine($outline, 30, 12, 17, 30)
}

for ($frame = 1; $frame -le 6; $frame++) {
    Save-Bmp "assets/effects/impact_$frame.bmp" 96 96 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $center = 48
        $radius = 8 + $frame * 7
        $outer = Pen 255 (230 - $frame * 18) 80 4
        $middle = Pen 255 80 55 3
        $inner = BrushA (220 - $frame * 22) 255 245 185
        $spark = Pen 120 230 255 2

        $g.DrawEllipse($outer, $center - $radius, $center - $radius, $radius * 2, $radius * 2)
        $g.DrawEllipse($middle, $center - [int]($radius * 0.62), $center - [int]($radius * 0.62),
                       [int]($radius * 1.24), [int]($radius * 1.24))
        if ($frame -lt 5) {
            $g.FillEllipse($inner, $center - 8, $center - 8, 16, 16)
        }

        for ($i = 0; $i -lt 10; $i++) {
            $angle = ($i * 36 + $frame * 11) * [Math]::PI / 180
            $x1 = [int]($center + [Math]::Cos($angle) * ($radius - 4))
            $y1 = [int]($center + [Math]::Sin($angle) * ($radius - 4))
            $x2 = [int]($center + [Math]::Cos($angle) * ($radius + 12 + $frame * 2))
            $y2 = [int]($center + [Math]::Sin($angle) * ($radius + 12 + $frame * 2))
            $g.DrawLine($(if ($i % 2 -eq 0) { $spark } else { $outer }), $x1, $y1, $x2, $y2)
        }
    }
}

function Save-Planet([string] $path, [int] $r, [int] $gColor, [int] $b, [int] $ringR, [int] $ringG, [int] $ringB) {
    Save-Bmp $path 256 256 {
        param($graphics, $w, $h)

        $graphics.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $graphics.ScaleTransform(2.0, 2.0)
        $gradient = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(14, 14, 100, 100)),
            (ColorRgb ([Math]::Min(255, $r + 60)) ([Math]::Min(255, $gColor + 60)) ([Math]::Min(255, $b + 60))),
            (ColorRgb ([Math]::Max(0, $r - 70)) ([Math]::Max(0, $gColor - 70)) ([Math]::Max(0, $b - 70))),
            135
        )
        $main = Brush $r $gColor $b
        $light = BrushA 120 255 255 255
        $ring = Pen $ringR $ringG $ringB 4
        $ringShadow = Pen 50 55 70 5
        $shine = Brush 255 255 255
        $outline = Pen 245 245 255 3
        $surface = Pen ([Math]::Min(255, $r + 40)) ([Math]::Min(255, $gColor + 40)) ([Math]::Min(255, $b + 40)) 2
        $surfaceDark = Pen ([Math]::Max(0, $r - 50)) ([Math]::Max(0, $gColor - 50)) ([Math]::Max(0, $b - 50)) 2

        $graphics.DrawEllipse($ringShadow, 2, 62, 124, 25)
        $graphics.FillEllipse($gradient, 14, 14, 100, 100)
        $graphics.FillEllipse($light, 28, 26, 42, 34)
        $graphics.DrawArc($surface, 25, 42, 78, 18, 185, 178)
        $graphics.DrawArc($surfaceDark, 24, 61, 80, 18, 10, 160)
        $graphics.DrawArc($surface, 31, 78, 64, 14, 185, 170)
        $graphics.FillEllipse((BrushA 80 255 255 255), 38, 54, 10, 7)
        $graphics.FillEllipse((BrushA 70 0 0 0), 79, 70, 12, 8)
        $graphics.DrawEllipse($ring, 2, 61, 124, 26)
        $graphics.DrawLine($ring, 28, 77, 100, 84)
        $graphics.DrawEllipse($outline, 14, 14, 100, 100)
        $graphics.FillEllipse($shine, 39, 36, 16, 16)
        $graphics.DrawArc((Pen 255 255 255 1), 24, 28, 78, 66, 205, 92)
        $gradient.Dispose()
        $main.Dispose()
    }
}

Save-Planet "assets/planetes/planete_rouge.bmp" 210 72 50 255 190 80
Save-Planet "assets/planetes/planete_bleue.bmp" 65 160 230 120 230 255
Save-Planet "assets/planetes/planete_violette.bmp" 145 90 210 230 210 255

for ($frame = 1; $frame -le 4; $frame++) {
    Save-Bmp "assets/boss/croiseur_$frame.bmp" 250 120 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $body = Brush 165 174 190
        $dark = Brush 38 46 62
        $panel = Brush 92 106 130
        $window = Brush 80 220 255
        $glow = if ($frame % 2 -eq 0) { Brush 255 70 35 } else { Brush 255 165 50 }
        $outline = Pen 245 245 255 2
        $red = Pen 255 55 45 3

        $g.FillPolygon($body, @(
            [System.Drawing.Point]::new(125, 116),
            [System.Drawing.Point]::new(8, 24),
            [System.Drawing.Point]::new(242, 24)
        ))
        $g.FillPolygon($dark, @(
            [System.Drawing.Point]::new(125, 98),
            [System.Drawing.Point]::new(54, 38),
            [System.Drawing.Point]::new(196, 38)
        ))
        $g.FillRectangle($panel, 72, 48, 106, 28)
        $g.FillRectangle($panel, 30, 65, 36, 28)
        $g.FillRectangle($panel, 184, 65, 36, 28)
        $g.FillEllipse($window, 108, 40, 34, 20)
        $g.DrawEllipse($outline, 108, 40, 34, 20)
        $g.DrawLine($red, 58, 88, 96, 103)
        $g.DrawLine($red, 192, 88, 154, 103)
        $g.DrawPolygon($outline, @(
            [System.Drawing.Point]::new(125, 116),
            [System.Drawing.Point]::new(8, 24),
            [System.Drawing.Point]::new(242, 24)
        ))
        $g.FillPolygon($glow, @(
            [System.Drawing.Point]::new(55, 23),
            [System.Drawing.Point]::new(78, 23),
            [System.Drawing.Point]::new(66, 3 + $frame * 2)
        ))
        $g.FillPolygon($glow, @(
            [System.Drawing.Point]::new(172, 23),
            [System.Drawing.Point]::new(195, 23),
            [System.Drawing.Point]::new(184, 3 + $frame * 2)
        ))
    }
}

function Save-ModernBackground([string] $path, [int] $seed, [int] $theme, [int] $variant) {
    Save-Bmp $path 1280 720 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $random = New-Object System.Random($seed)
        $top = if ($theme -eq 0) { ColorRgb 2 8 34 } elseif ($theme -eq 1) { ColorRgb 21 5 38 } else { ColorRgb 24 8 3 }
        $bottom = if ($theme -eq 0) { ColorRgb 0 1 10 } elseif ($theme -eq 1) { ColorRgb 4 1 16 } else { ColorRgb 2 0 0 }
        $space = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(0, 0, $w, $h)), $top, $bottom, 90
        )
        $g.FillRectangle($space, 0, 0, $w, $h)

        for ($i = 0; $i -lt 520; $i++) {
            $x = $random.Next(0, $w)
            $y = $random.Next(0, $h)
            $size = if ($i % 29 -eq 0) { 3 } elseif ($i % 9 -eq 0) { 2 } else { 1 }
            $star = if ($theme -eq 0) { Brush 210 235 255 } elseif ($theme -eq 1) { Brush 235 210 255 } else { Brush 255 220 160 }
            $g.FillEllipse($star, $x, $y, $size, $size)
        }

        if ($theme -eq 0) {
            $cx = 440 + $variant * 36
            $cy = 290 + ($variant % 2) * 32
            for ($i = 0; $i -lt 18; $i++) {
                $g.FillEllipse((BrushA 35 50 165 255), $cx - 560 + $random.Next(0, 560), $cy - 210 + $random.Next(0, 350),
                               360 + $random.Next(0, 330), 95 + $random.Next(0, 160))
                if ($i % 3 -eq 0) {
                    $g.FillEllipse((BrushA 28 115 235 255), $cx - 460 + $random.Next(0, 500), $cy - 150 + $random.Next(0, 300),
                                   230 + $random.Next(0, 230), 60 + $random.Next(0, 110))
                }
            }
            $g.FillEllipse((BrushA 220 230 250 255), $cx - 54, $cy - 54, 108, 108)
            for ($i = 0; $i -lt 11; $i++) {
                $rect = [System.Drawing.Rectangle]::new($cx - 470 + $i * 25, $cy - 190 + $i * 13, 940 - $i * 50, 380 - $i * 26)
                $g.DrawArc((Pen 120 205 255 3), $rect, 195 + $i * 5, 150)
                $g.DrawArc((Pen 240 248 255 2), $rect, 18 + $i * 5, 138)
            }
            $g.FillEllipse((Brush 55 125 210), 1000, 82, 165, 165)
            $g.FillEllipse((BrushA 120 2 8 34), 1065, 100, 82, 120)
            $g.DrawArc((Pen 180 235 255 4), 960, 142, 235, 45, 350, 185)
        }
        elseif ($theme -eq 1) {
            for ($i = 0; $i -lt 28; $i++) {
                $g.FillEllipse((BrushA 42 145 55 255), -120 + $random.Next(0, $w), 40 + $random.Next(0, 520),
                               260 + $random.Next(0, 360), 80 + $random.Next(0, 180))
                $g.FillEllipse((BrushA 36 255 75 185), -80 + $random.Next(0, $w), 80 + $random.Next(0, 470),
                               230 + $random.Next(0, 320), 70 + $random.Next(0, 160))
                if ($i % 4 -eq 0) {
                    $g.DrawLine((Pen 100 245 255 1), $random.Next(0, $w), $random.Next(0, $h),
                                $random.Next(0, $w), $random.Next(0, $h))
                }
            }
            $px = 96 + $variant * 28
            $py = 90 + ($variant % 2) * 26
            $g.FillEllipse((Brush 92 62 190), $px, $py, 220, 220)
            $g.FillEllipse((BrushA 120 20 10 55), $px + 78, $py + 35, 118, 156)
            $g.DrawArc((Pen 245 205 255 5), $px - 55, $py + 92, 330, 70, 350, 185)
            $g.DrawArc((Pen 85 55 140 6), $px - 55, $py + 100, 330, 62, 170, 178)
            $g.FillEllipse((BrushA 105 255 255 255), $px + 48, $py + 52, 38, 30)
        }
        else {
            for ($i = 0; $i -lt 22; $i++) {
                $g.FillEllipse((BrushA 37 255 170 60), -90 + $random.Next(0, $w), 90 + $random.Next(0, 470),
                               260 + $random.Next(0, 360), 65 + $random.Next(0, 130))
                $g.FillEllipse((BrushA 28 255 60 45), 60 + $random.Next(0, $w - 80), 140 + $random.Next(0, 430),
                               180 + $random.Next(0, 250), 55 + $random.Next(0, 120))
            }
            $cx = 670 - $variant * 20
            $cy = 280 + ($variant % 3) * 24
            $g.DrawArc((Pen 255 205 85 7), $cx - 240, $cy - 68, 480, 136, 350, 190)
            $g.DrawArc((Pen 255 92 65 4), $cx - 300, $cy - 95, 600, 190, 5, 170)
            $g.FillEllipse((Brush 0 0 2), $cx - 92, $cy - 92, 184, 184)
            $g.DrawEllipse((Pen 255 235 175 3), $cx - 100, $cy - 100, 200, 200)
            for ($i = 0; $i -lt 16; $i++) {
                $sx = $random.Next(0, $w)
                $sy = $random.Next(40, $h - 80)
                $g.DrawLine((Pen 255 220 145 1), $sx, $sy, $sx + 120, $sy + 24)
            }
        }

        $space.Dispose()
    }
}

function Save-ModernShip {
    Save-Bmp "assets/vaisseau/vaisseau.bmp" 192 120 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $body = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(28, 4, 136, 96)),
            (ColorRgb 205 225 238),
            (ColorRgb 24 38 62),
            90
        )
        $wing = Brush 34 56 88
        $dark = Brush 9 16 30
        $cyan = Brush 60 230 255
        $glass = BrushA 210 85 245 255
        $orange = Brush 255 145 55
        $outline = Pen 180 238 255 2
        $hot = Pen 255 235 150 2

        $g.FillPolygon($wing, @(
            [System.Drawing.Point]::new(18, 92),
            [System.Drawing.Point]::new(74, 58),
            [System.Drawing.Point]::new(60, 98)
        ))
        $g.FillPolygon($wing, @(
            [System.Drawing.Point]::new(174, 92),
            [System.Drawing.Point]::new(118, 58),
            [System.Drawing.Point]::new(132, 98)
        ))
        $g.FillPolygon($body, @(
            [System.Drawing.Point]::new(96, 4),
            [System.Drawing.Point]::new(42, 96),
            [System.Drawing.Point]::new(76, 84),
            [System.Drawing.Point]::new(96, 112),
            [System.Drawing.Point]::new(116, 84),
            [System.Drawing.Point]::new(150, 96)
        ))
        $g.FillPolygon($dark, @(
            [System.Drawing.Point]::new(96, 18),
            [System.Drawing.Point]::new(70, 78),
            [System.Drawing.Point]::new(122, 78)
        ))
        $g.FillEllipse($glass, 75, 24, 42, 28)
        $g.DrawEllipse($outline, 75, 24, 42, 28)
        $g.FillRectangle($cyan, 64, 78, 64, 7)
        $g.FillRectangle((BrushA 180 255 255 255), 70, 80, 52, 2)
        $g.DrawPolygon($outline, @(
            [System.Drawing.Point]::new(96, 4),
            [System.Drawing.Point]::new(42, 96),
            [System.Drawing.Point]::new(76, 84),
            [System.Drawing.Point]::new(96, 112),
            [System.Drawing.Point]::new(116, 84),
            [System.Drawing.Point]::new(150, 96)
        ))
        $g.FillPolygon($orange, @(
            [System.Drawing.Point]::new(74, 118),
            [System.Drawing.Point]::new(88, 84),
            [System.Drawing.Point]::new(94, 118)
        ))
        $g.FillPolygon($orange, @(
            [System.Drawing.Point]::new(98, 118),
            [System.Drawing.Point]::new(104, 84),
            [System.Drawing.Point]::new(118, 118)
        ))
        $g.DrawLine($hot, 82, 106, 88, 119)
        $g.DrawLine($hot, 110, 106, 104, 119)
        $body.Dispose()
    }
}

function Save-ModernPlanet([string] $path, [int] $theme) {
    Save-Bmp $path 256 256 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $base = if ($theme -eq 0) { ColorRgb 55 150 235 } elseif ($theme -eq 1) { ColorRgb 135 75 225 } else { ColorRgb 215 82 50 }
        $dark = if ($theme -eq 0) { ColorRgb 8 28 75 } elseif ($theme -eq 1) { ColorRgb 35 18 88 } else { ColorRgb 85 22 18 }
        $ringColor = if ($theme -eq 0) { ColorRgb 160 235 255 } elseif ($theme -eq 1) { ColorRgb 245 190 255 } else { ColorRgb 255 205 95 }
        $planetBrush = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(38, 34, 180, 180)), $base, $dark, 135
        )

        $g.DrawEllipse((Pen 25 32 48 8), 8, 121, 240, 46)
        $g.FillEllipse($planetBrush, 38, 34, 180, 180)
        for ($i = 0; $i -lt 9; $i++) {
            $yy = 68 + $i * 14
            $g.DrawArc((Pen ([Math]::Min(255, $base.R + 25)) ([Math]::Min(255, $base.G + 25)) ([Math]::Min(255, $base.B + 25)) 2),
                       54, $yy, 148, 22, 184, 172)
            if ($i % 2 -eq 0) {
                $g.DrawArc((Pen ([Math]::Max(0, $dark.R - 2)) ([Math]::Max(0, $dark.G - 2)) ([Math]::Max(0, $dark.B - 2)) 2),
                           52, $yy + 8, 152, 20, 10, 155)
            }
        }
        $g.FillEllipse((BrushA 75 255 255 255), 70, 58, 58, 44)
        $g.FillEllipse((BrushA 95 0 0 0), 142, 72, 62, 120)
        $g.DrawEllipse((Pen $ringColor.R $ringColor.G $ringColor.B 5), 8, 118, 240, 52)
        $g.DrawArc((Pen 35 38 58 7), 8, 126, 240, 44, 170, 180)
        $g.DrawEllipse((Pen 245 248 255 3), 38, 34, 180, 180)
        $planetBrush.Dispose()
    }
}

function Save-ModernProjectiles {
    Save-Bmp "assets/projectiles/projectile_normal.bmp" 24 72 {
        param($g, $w, $h)
        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $g.FillEllipse((BrushA 110 70 220 255), 3, 0, 18, 72)
        $g.FillEllipse((Brush 240 255 255), 8, 8, 8, 54)
        $g.DrawEllipse((Pen 100 235 255 2), 3, 0, 18, 72)
    }
    Save-Bmp "assets/projectiles/projectile_large.bmp" 108 40 {
        param($g, $w, $h)
        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $g.FillEllipse((BrushA 95 80 230 255), 0, 2, 108, 36)
        $g.FillEllipse((Brush 245 255 255), 9, 11, 90, 18)
        $g.FillRectangle((Brush 255 230 120), 22, 18, 64, 4)
        $g.DrawEllipse((Pen 120 245 255 2), 0, 2, 108, 36)
    }
    Save-Bmp "assets/projectiles/projectile_boss.bmp" 40 104 {
        param($g, $w, $h)
        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $g.FillEllipse((BrushA 110 255 28 36), 4, 0, 32, 104)
        $g.FillEllipse((Brush 255 240 235), 14, 10, 12, 80)
        $g.DrawEllipse((Pen 255 90 90 3), 4, 0, 32, 104)
    }
}

Save-ModernBackground "assets/fonds/fond_menu.bmp" 900 0 4
for ($i = 1; $i -le 15; $i++) {
    $theme = [int](($i - 1) / 5)
    $variant = ($i - 1) % 5
    Save-ModernBackground "assets/fonds/fond$i.bmp" (3000 + $i * 83) $theme $variant
}
Save-ModernShip
Save-ModernPlanet "assets/planetes/planete_bleue.bmp" 0
Save-ModernPlanet "assets/planetes/planete_violette.bmp" 1
Save-ModernPlanet "assets/planetes/planete_rouge.bmp" 2
Save-ModernProjectiles

function Save-NeoBackground([string] $path, [int] $seed, [int] $theme, [int] $variant) {
    Save-Bmp $path 1280 720 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $random = New-Object System.Random($seed)
        $top = if ($theme -eq 0) { ColorRgb 0 16 28 } elseif ($theme -eq 1) { ColorRgb 18 7 34 } else { ColorRgb 28 9 6 }
        $bottom = if ($theme -eq 0) { ColorRgb 2 3 11 } elseif ($theme -eq 1) { ColorRgb 3 2 13 } else { ColorRgb 4 1 1 }
        $space = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(0, 0, $w, $h)), $top, $bottom, 90
        )
        $g.FillRectangle($space, 0, 0, $w, $h)

        for ($i = 0; $i -lt 650; $i++) {
            $x = $random.Next(0, $w)
            $y = $random.Next(0, $h)
            $size = if ($i % 37 -eq 0) { 3 } elseif ($i % 8 -eq 0) { 2 } else { 1 }
            $star = if ($i % 13 -eq 0) { Brush 255 218 125 } elseif ($i % 5 -eq 0) { Brush 110 245 255 } else { Brush 235 240 255 }
            $g.FillRectangle($star, $x, $y, $size, $size)
        }

        for ($i = 0; $i -lt 8; $i++) {
            $sx = -120 + $random.Next(0, $w)
            $sy = 80 + $random.Next(0, $h - 180)
            $g.DrawLine((Pen 80 240 255 1), $sx, $sy, $sx + 190 + $variant * 20, $sy + 34)
        }

        if ($theme -eq 0) {
            $planetX = 910 - $variant * 24
            $planetY = 78 + ($variant % 2) * 28
            for ($i = 0; $i -lt 18; $i++) {
                $g.FillEllipse((BrushA 34 20 180 175), -130 + $random.Next(0, 780), 80 + $random.Next(0, 390),
                               360 + $random.Next(0, 260), 70 + $random.Next(0, 120))
                if ($i % 2 -eq 0) {
                    $g.FillEllipse((BrushA 30 255 80 150), 20 + $random.Next(0, 720), 110 + $random.Next(0, 360),
                                   210 + $random.Next(0, 220), 55 + $random.Next(0, 95))
                }
            }
            $g.FillEllipse((Brush 38 170 190), $planetX, $planetY, 210, 210)
            $g.FillEllipse((BrushA 120 0 18 32), $planetX + 76, $planetY + 26, 110, 155)
            $g.DrawArc((Pen 255 215 120 4), $planetX - 58, $planetY + 90, 326, 68, 350, 185)
        }
        elseif ($theme -eq 1) {
            for ($i = 0; $i -lt 24; $i++) {
                $g.FillEllipse((BrushA 42 125 60 255), -110 + $random.Next(0, $w), 50 + $random.Next(0, 500),
                               260 + $random.Next(0, 320), 80 + $random.Next(0, 150))
                $g.FillEllipse((BrushA 34 60 240 170), -50 + $random.Next(0, $w), 100 + $random.Next(0, 430),
                               200 + $random.Next(0, 260), 65 + $random.Next(0, 130))
            }
            $g.FillEllipse((Brush 96 78 215), 80 + $variant * 34, 92, 230, 230)
            $g.FillEllipse((BrushA 125 16 8 48), 168 + $variant * 34, 128, 108, 154)
            $g.DrawArc((Pen 120 255 190 5), 28 + $variant * 34, 195, 334, 68, 350, 185)
        }
        else {
            for ($i = 0; $i -lt 30; $i++) {
                $ax = $random.Next(20, $w - 90)
                $ay = $random.Next(70, $h - 110)
                $g.FillPolygon((Brush 105 84 72), @(
                    [System.Drawing.Point]::new($ax, $ay + 14),
                    [System.Drawing.Point]::new($ax + 28, $ay),
                    [System.Drawing.Point]::new($ax + 68, $ay + 16),
                    [System.Drawing.Point]::new($ax + 48, $ay + 46),
                    [System.Drawing.Point]::new($ax + 12, $ay + 39)
                ))
                $g.DrawLine((Pen 230 175 105 1), $ax + 8, $ay + 16, $ax + 48, $ay + 28)
            }
            $cx = 690 - $variant * 18
            $cy = 285 + ($variant % 2) * 26
            $g.DrawArc((Pen 255 205 85 8), $cx - 260, $cy - 75, 520, 150, 350, 190)
            $g.DrawArc((Pen 255 70 120 4), $cx - 330, $cy - 108, 660, 216, 8, 166)
            $g.FillEllipse((Brush 0 0 3), $cx - 96, $cy - 96, 192, 192)
            $g.DrawEllipse((Pen 255 242 180 3), $cx - 102, $cy - 102, 204, 204)
        }

        $gridY = 540
        $g.DrawLine((Pen 110 245 255 2), 0, $gridY, $w, $gridY - 64)
        for ($x = 0; $x -lt $w; $x += 96) {
            $g.DrawLine((Pen 35 90 120 1), $x, $h, $x + 350, $gridY - 42)
        }
        $space.Dispose()
    }
}

function Save-NeoShip {
    Save-Bmp "assets/vaisseau/vaisseau.bmp" 192 120 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $body = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(34, 4, 124, 104)),
            (ColorRgb 245 248 240),
            (ColorRgb 28 45 76),
            90
        )
        $wing = Brush 24 76 103
        $shadow = Brush 7 14 27
        $trim = Brush 255 70 135
        $cyan = Brush 75 245 255
        $gold = Brush 255 212 85
        $outline = Pen 230 248 255 2

        $g.FillPolygon($wing, @(
            [System.Drawing.Point]::new(6, 82),
            [System.Drawing.Point]::new(72, 52),
            [System.Drawing.Point]::new(56, 102),
            [System.Drawing.Point]::new(25, 107)
        ))
        $g.FillPolygon($wing, @(
            [System.Drawing.Point]::new(186, 82),
            [System.Drawing.Point]::new(120, 52),
            [System.Drawing.Point]::new(136, 102),
            [System.Drawing.Point]::new(167, 107)
        ))
        $g.FillPolygon($body, @(
            [System.Drawing.Point]::new(96, 2),
            [System.Drawing.Point]::new(52, 92),
            [System.Drawing.Point]::new(80, 82),
            [System.Drawing.Point]::new(96, 116),
            [System.Drawing.Point]::new(112, 82),
            [System.Drawing.Point]::new(140, 92)
        ))
        $g.FillPolygon($shadow, @(
            [System.Drawing.Point]::new(96, 16),
            [System.Drawing.Point]::new(74, 72),
            [System.Drawing.Point]::new(118, 72)
        ))
        $g.FillEllipse((BrushA 220 85 245 255), 76, 22, 40, 30)
        $g.FillEllipse((BrushA 190 255 255 255), 86, 27, 14, 9)
        $g.FillRectangle($cyan, 60, 78, 72, 8)
        $g.FillRectangle($trim, 67, 89, 58, 5)
        $g.DrawLine((Pen 255 255 255 1), 68, 80, 124, 80)
        $g.DrawPolygon($outline, @(
            [System.Drawing.Point]::new(96, 2),
            [System.Drawing.Point]::new(52, 92),
            [System.Drawing.Point]::new(80, 82),
            [System.Drawing.Point]::new(96, 116),
            [System.Drawing.Point]::new(112, 82),
            [System.Drawing.Point]::new(140, 92)
        ))
        $g.FillPolygon($gold, @(
            [System.Drawing.Point]::new(72, 119),
            [System.Drawing.Point]::new(87, 84),
            [System.Drawing.Point]::new(94, 119)
        ))
        $g.FillPolygon($gold, @(
            [System.Drawing.Point]::new(98, 119),
            [System.Drawing.Point]::new(105, 84),
            [System.Drawing.Point]::new(120, 119)
        ))
        $body.Dispose()
    }
}

function Save-NeoPlanet([string] $path, [int] $theme) {
    Save-Bmp $path 256 256 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $base = if ($theme -eq 0) { ColorRgb 44 188 205 } elseif ($theme -eq 1) { ColorRgb 150 82 228 } else { ColorRgb 228 96 58 }
        $dark = if ($theme -eq 0) { ColorRgb 3 42 70 } elseif ($theme -eq 1) { ColorRgb 36 14 92 } else { ColorRgb 92 22 16 }
        $accent = if ($theme -eq 0) { ColorRgb 255 218 95 } elseif ($theme -eq 1) { ColorRgb 92 255 190 } else { ColorRgb 255 204 82 }
        $planetBrush = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(30, 30, 196, 196)), $base, $dark, 135
        )

        $g.FillEllipse((BrushA 70 $accent.R $accent.G $accent.B), 10, 122, 236, 36)
        $g.FillEllipse($planetBrush, 34, 30, 188, 188)
        $g.FillEllipse((BrushA 85 255 255 255), 66, 54, 62, 46)
        $g.FillEllipse((BrushA 115 0 0 0), 144, 72, 62, 118)
        for ($i = 0; $i -lt 7; $i++) {
            $yy = 70 + $i * 18
            $g.DrawArc((Pen $accent.R $accent.G $accent.B 3), 52, $yy, 154, 24, 188, 164)
        }
        $g.FillEllipse((BrushA 130 12 18 38), 76, 128, 24, 16)
        $g.FillEllipse((BrushA 115 12 18 38), 134, 104, 18, 13)
        $g.DrawEllipse((Pen 245 248 255 3), 34, 30, 188, 188)
        $g.DrawArc((Pen $accent.R $accent.G $accent.B 6), 8, 120, 240, 42, 350, 185)
        $planetBrush.Dispose()
    }
}

function Save-NeoProjectiles {
    Save-Bmp "assets/projectiles/projectile_normal.bmp" 24 72 {
        param($g, $w, $h)
        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $g.FillPolygon((Brush 80 245 255), @(
            [System.Drawing.Point]::new(12, 0),
            [System.Drawing.Point]::new(20, 18),
            [System.Drawing.Point]::new(14, 72),
            [System.Drawing.Point]::new(4, 72),
            [System.Drawing.Point]::new(8, 18)
        ))
        $g.FillRectangle((Brush 255 255 255), 10, 10, 4, 48)
        $g.DrawLine((Pen 255 75 210 2), 4, 70, 20, 12)
    }
    Save-Bmp "assets/projectiles/projectile_large.bmp" 108 40 {
        param($g, $w, $h)
        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $g.FillPolygon((BrushA 150 80 230 255), @(
            [System.Drawing.Point]::new(0, 20),
            [System.Drawing.Point]::new(18, 4),
            [System.Drawing.Point]::new(90, 4),
            [System.Drawing.Point]::new(108, 20),
            [System.Drawing.Point]::new(90, 36),
            [System.Drawing.Point]::new(18, 36)
        ))
        $g.FillRectangle((Brush 248 255 255), 14, 15, 80, 10)
        $g.DrawLine((Pen 255 75 210 3), 4, 20, 104, 20)
        $g.DrawPolygon((Pen 120 245 255 2), @(
            [System.Drawing.Point]::new(0, 20),
            [System.Drawing.Point]::new(18, 4),
            [System.Drawing.Point]::new(90, 4),
            [System.Drawing.Point]::new(108, 20),
            [System.Drawing.Point]::new(90, 36),
            [System.Drawing.Point]::new(18, 36)
        ))
    }
    Save-Bmp "assets/projectiles/projectile_boss.bmp" 40 104 {
        param($g, $w, $h)
        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $g.FillPolygon((Brush 255 42 70), @(
            [System.Drawing.Point]::new(20, 0),
            [System.Drawing.Point]::new(36, 28),
            [System.Drawing.Point]::new(27, 104),
            [System.Drawing.Point]::new(13, 104),
            [System.Drawing.Point]::new(4, 28)
        ))
        $g.FillRectangle((Brush 255 232 210), 17, 12, 6, 76)
        $g.DrawLine((Pen 255 204 82 2), 8, 92, 32, 20)
    }
}

Save-NeoBackground "assets/fonds/fond_menu.bmp" 4900 0 4
for ($i = 1; $i -le 15; $i++) {
    $theme = [int](($i - 1) / 5)
    $variant = ($i - 1) % 5
    Save-NeoBackground "assets/fonds/fond$i.bmp" (5000 + $i * 97) $theme $variant
}
Save-NeoShip
Save-NeoPlanet "assets/planetes/planete_bleue.bmp" 0
Save-NeoPlanet "assets/planetes/planete_violette.bmp" 1
Save-NeoPlanet "assets/planetes/planete_rouge.bmp" 2
Save-NeoProjectiles

function Save-CyberBackground([string] $path, [int] $seed, [int] $theme, [int] $variant) {
    Save-Bmp $path 1280 720 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $random = New-Object System.Random($seed)
        $top = if ($theme -eq 0) { ColorRgb 3 20 26 } elseif ($theme -eq 1) { ColorRgb 12 10 30 } else { ColorRgb 25 8 8 }
        $bottom = if ($theme -eq 0) { ColorRgb 0 3 9 } elseif ($theme -eq 1) { ColorRgb 2 4 12 } else { ColorRgb 4 1 2 }
        $space = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(0, 0, $w, $h)), $top, $bottom, 90
        )
        $g.FillRectangle($space, 0, 0, $w, $h)

        for ($i = 0; $i -lt 420; $i++) {
            $x = $random.Next(0, $w)
            $y = $random.Next(0, $h)
            $size = if ($i % 31 -eq 0) { 3 } elseif ($i % 7 -eq 0) { 2 } else { 1 }
            $star = if ($i % 11 -eq 0) { Brush 255 215 120 } elseif ($i % 3 -eq 0) { Brush 95 245 255 } else { Brush 230 238 255 }
            $g.FillRectangle($star, $x, $y, $size, $size)
        }

        if ($theme -eq 0) {
            $horizon = 470 + ($variant % 2) * 16
            $g.FillEllipse((BrushA 175 20 140 160), 610 - $variant * 24, 265, 520, 520)
            $g.FillEllipse((BrushA 145 4 16 28), 720 - $variant * 24, 305, 420, 470)
            $g.DrawArc((Pen 255 210 105 5), 572 - $variant * 24, 435, 600, 118, 190, 152)
            for ($x = -40; $x -lt 1030; $x += 78) {
                $height = 55 + (($x + $variant * 31) % 120)
                $g.FillRectangle((Brush 12 28 40), $x, $horizon - $height, 54, $height)
                $g.FillRectangle((Brush 35 190 205), $x + 8, $horizon - $height + 12, 10, 3)
                $g.FillRectangle((Brush 255 95 145), $x + 28, $horizon - $height + 28, 8, 3)
            }
            $g.FillPolygon((Brush 8 14 24), @(
                [System.Drawing.Point]::new(0, $horizon),
                [System.Drawing.Point]::new(960, $horizon - 50),
                [System.Drawing.Point]::new(960, $h),
                [System.Drawing.Point]::new(0, $h)
            ))
            for ($x = -20; $x -lt 980; $x += 88) {
                $g.DrawLine((Pen 50 210 220 2), $x, $h, $x + 240, $horizon - 20)
            }
            for ($y = $horizon + 22; $y -lt $h; $y += 38) {
                $g.DrawLine((Pen 255 95 145 1), 0, $y, 960, $y - 45)
            }
        }
        elseif ($theme -eq 1) {
            $cx = 470 + $variant * 22
            $cy = 310 + ($variant % 2) * 22
            for ($r = 520; $r -gt 80; $r -= 48) {
                $color = if (($r / 48) % 2 -eq 0) { Pen 60 225 255 2 } else { Pen 255 80 175 2 }
                $g.DrawPolygon($color, @(
                    [System.Drawing.Point]::new($cx, $cy - [int]($r * 0.36)),
                    [System.Drawing.Point]::new($cx + [int]($r * 0.62), $cy),
                    [System.Drawing.Point]::new($cx, $cy + [int]($r * 0.36)),
                    [System.Drawing.Point]::new($cx - [int]($r * 0.62), $cy)
                ))
            }
            for ($i = 0; $i -lt 26; $i++) {
                $angle = ($i * 14 + $variant * 7) * [Math]::PI / 180
                $x2 = [int]($cx + [Math]::Cos($angle) * 610)
                $y2 = [int]($cy + [Math]::Sin($angle) * 360)
                $pen = if ($i % 2 -eq 0) { Pen 90 245 255 1 } else { Pen 255 90 180 1 }
                $g.DrawLine($pen, $cx, $cy, $x2, $y2)
            }
            for ($i = 0; $i -lt 20; $i++) {
                $x = $random.Next(20, 920)
                $y = $random.Next(70, 610)
                $g.DrawPolygon((Pen 170 205 225 1), @(
                    [System.Drawing.Point]::new($x, $y),
                    [System.Drawing.Point]::new($x + 38, $y + 10),
                    [System.Drawing.Point]::new($x + 12, $y + 38)
                ))
            }
        }
        else {
            $g.FillEllipse((BrushA 125 255 96 42), 690, 64, 250, 250)
            $g.FillEllipse((BrushA 80 255 210 90), 626, 0, 380, 380)
            for ($i = 0; $i -lt 28; $i++) {
                $ax = $random.Next(20, 900)
                $ay = $random.Next(80, 580)
                $g.FillPolygon((Brush 96 84 78), @(
                    [System.Drawing.Point]::new($ax, $ay + 16),
                    [System.Drawing.Point]::new($ax + 24, $ay),
                    [System.Drawing.Point]::new($ax + 62, $ay + 14),
                    [System.Drawing.Point]::new($ax + 44, $ay + 42),
                    [System.Drawing.Point]::new($ax + 8, $ay + 38)
                ))
                $g.DrawLine((Pen 255 190 105 1), $ax + 7, $ay + 16, $ax + 45, $ay + 26)
            }
            $g.FillPolygon((Brush 10 16 24), @(
                [System.Drawing.Point]::new(0, 540),
                [System.Drawing.Point]::new(960, 470),
                [System.Drawing.Point]::new(960, $h),
                [System.Drawing.Point]::new(0, $h)
            ))
            for ($x = 0; $x -lt 980; $x += 72) {
                $g.DrawLine((Pen 255 210 90 2), $x, 570, $x + 50, 566)
                $g.DrawLine((Pen 80 230 255 1), $x + 12, 620, $x + 180, 500)
            }
        }

        $g.FillRectangle((BrushA 80 0 0 0), 960, 0, 320, $h)
        $space.Dispose()
    }
}

function Save-CyberShip {
    Save-Bmp "assets/vaisseau/vaisseau.bmp" 192 120 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $metal = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(34, 4, 124, 108)),
            (ColorRgb 238 244 236),
            (ColorRgb 22 34 52),
            90
        )
        $dark = Brush 6 13 24
        $wing = Brush 18 65 82
        $mint = Brush 80 255 205
        $pink = Brush 255 76 150
        $glass = BrushA 225 92 238 255
        $outline = Pen 232 250 255 2

        $g.FillPolygon($wing, @(
            [System.Drawing.Point]::new(8, 68),
            [System.Drawing.Point]::new(70, 48),
            [System.Drawing.Point]::new(62, 88),
            [System.Drawing.Point]::new(22, 104)
        ))
        $g.FillPolygon($wing, @(
            [System.Drawing.Point]::new(184, 68),
            [System.Drawing.Point]::new(122, 48),
            [System.Drawing.Point]::new(130, 88),
            [System.Drawing.Point]::new(170, 104)
        ))
        $g.FillPolygon($metal, @(
            [System.Drawing.Point]::new(96, 4),
            [System.Drawing.Point]::new(55, 82),
            [System.Drawing.Point]::new(79, 78),
            [System.Drawing.Point]::new(88, 110),
            [System.Drawing.Point]::new(104, 110),
            [System.Drawing.Point]::new(113, 78),
            [System.Drawing.Point]::new(137, 82)
        ))
        $g.FillPolygon($dark, @(
            [System.Drawing.Point]::new(96, 18),
            [System.Drawing.Point]::new(76, 66),
            [System.Drawing.Point]::new(116, 66)
        ))
        $g.FillEllipse($glass, 78, 24, 36, 26)
        $g.FillRectangle($mint, 60, 76, 72, 6)
        $g.FillRectangle($pink, 69, 88, 54, 5)
        $g.FillEllipse($mint, 26, 84, 18, 10)
        $g.FillEllipse($mint, 148, 84, 18, 10)
        $g.DrawPolygon($outline, @(
            [System.Drawing.Point]::new(96, 4),
            [System.Drawing.Point]::new(55, 82),
            [System.Drawing.Point]::new(79, 78),
            [System.Drawing.Point]::new(88, 110),
            [System.Drawing.Point]::new(104, 110),
            [System.Drawing.Point]::new(113, 78),
            [System.Drawing.Point]::new(137, 82)
        ))
        $g.FillPolygon((Brush 255 210 80), @(
            [System.Drawing.Point]::new(84, 119),
            [System.Drawing.Point]::new(91, 93),
            [System.Drawing.Point]::new(96, 119)
        ))
        $g.FillPolygon((Brush 255 210 80), @(
            [System.Drawing.Point]::new(96, 119),
            [System.Drawing.Point]::new(101, 93),
            [System.Drawing.Point]::new(108, 119)
        ))
        $metal.Dispose()
    }
}

function Save-CyberBubble([string] $path, [int] $theme) {
    Save-Bmp $path 256 256 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $base = if ($theme -eq 0) { ColorRgb 58 238 218 } elseif ($theme -eq 1) { ColorRgb 188 92 255 } else { ColorRgb 255 126 82 }
        $dark = if ($theme -eq 0) { ColorRgb 6 42 58 } elseif ($theme -eq 1) { ColorRgb 34 14 72 } else { ColorRgb 82 24 22 }
        $accent = if ($theme -eq 0) { ColorRgb 255 230 120 } elseif ($theme -eq 1) { ColorRgb 90 255 190 } else { ColorRgb 110 240 255 }
        $orb = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(34, 34, 188, 188)), $base, $dark, 135
        )

        $g.FillEllipse((BrushA 50 ($base.R) ($base.G) ($base.B)), 18, 18, 220, 220)
        $g.FillEllipse($orb, 38, 38, 180, 180)
        $g.FillEllipse((BrushA 90 255 255 255), 62, 58, 62, 42)
        $g.FillEllipse((BrushA 90 0 0 0), 140, 68, 58, 118)
        $g.DrawPolygon((Pen ($accent.R) ($accent.G) ($accent.B) 4), @(
            [System.Drawing.Point]::new(128, 50),
            [System.Drawing.Point]::new(190, 92),
            [System.Drawing.Point]::new(178, 166),
            [System.Drawing.Point]::new(128, 206),
            [System.Drawing.Point]::new(66, 164),
            [System.Drawing.Point]::new(78, 92)
        ))
        $g.DrawLine((Pen 245 250 255 2), 78, 92, 178, 166)
        $g.DrawLine((Pen ($accent.R) ($accent.G) ($accent.B) 2), 190, 92, 66, 164)
        $g.FillEllipse((BrushA 130 255 255 255), 84, 76, 22, 18)
        $g.DrawEllipse((Pen 238 250 255 3), 38, 38, 180, 180)
        $orb.Dispose()
    }
}

function Save-CyberProjectiles {
    Save-Bmp "assets/projectiles/projectile_normal.bmp" 18 70 {
        param($g, $w, $h)
        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $g.FillRectangle((BrushA 120 70 240 255), 5, 2, 8, 66)
        $g.FillRectangle((Brush 250 255 255), 8, 9, 2, 48)
        $g.DrawLine((Pen 255 80 170 1), 4, 66, 13, 8)
    }
    Save-Bmp "assets/projectiles/projectile_large.bmp" 92 34 {
        param($g, $w, $h)
        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $g.FillRectangle((BrushA 120 60 230 255), 3, 9, 86, 16)
        $g.FillRectangle((Brush 250 255 255), 12, 14, 68, 5)
        $g.DrawLine((Pen 255 80 170 2), 6, 17, 86, 17)
    }
    Save-Bmp "assets/projectiles/projectile_boss.bmp" 26 92 {
        param($g, $w, $h)
        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $g.FillRectangle((BrushA 135 255 55 70), 7, 2, 12, 88)
        $g.FillRectangle((Brush 255 235 220), 11, 11, 4, 64)
        $g.DrawLine((Pen 255 210 90 2), 6, 82, 20, 14)
    }
}

Save-CyberBackground "assets/fonds/fond_menu.bmp" 8100 1 2
for ($i = 1; $i -le 15; $i++) {
    $theme = [int](($i - 1) / 5)
    $variant = ($i - 1) % 5
    Save-CyberBackground "assets/fonds/fond$i.bmp" (8200 + $i * 113) $theme $variant
}
Save-CyberShip
Save-CyberBubble "assets/planetes/planete_bleue.bmp" 0
Save-CyberBubble "assets/planetes/planete_violette.bmp" 1
Save-CyberBubble "assets/planetes/planete_rouge.bmp" 2
Save-CyberProjectiles

function Save-DroneShip {
    Save-Bmp "assets/vaisseau/vaisseau.bmp" 192 120 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $body = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(42, 18, 108, 82)),
            (ColorRgb 236 244 238),
            (ColorRgb 18 35 54),
            90
        )
        $pod = Brush 16 58 72
        $dark = Brush 6 14 26
        $mint = Brush 72 255 205
        $pink = Brush 255 76 150
        $amber = Brush 255 210 78
        $glass = BrushA 225 95 238 255
        $outline = Pen 230 250 255 2

        $g.FillPolygon($pod, @(
            [System.Drawing.Point]::new(6, 68),
            [System.Drawing.Point]::new(30, 46),
            [System.Drawing.Point]::new(70, 58),
            [System.Drawing.Point]::new(60, 92),
            [System.Drawing.Point]::new(22, 96)
        ))
        $g.FillPolygon($pod, @(
            [System.Drawing.Point]::new(186, 68),
            [System.Drawing.Point]::new(162, 46),
            [System.Drawing.Point]::new(122, 58),
            [System.Drawing.Point]::new(132, 92),
            [System.Drawing.Point]::new(170, 96)
        ))
        $g.FillPolygon($body, @(
            [System.Drawing.Point]::new(68, 24),
            [System.Drawing.Point]::new(124, 24),
            [System.Drawing.Point]::new(150, 60),
            [System.Drawing.Point]::new(124, 96),
            [System.Drawing.Point]::new(68, 96),
            [System.Drawing.Point]::new(42, 60)
        ))
        $g.FillPolygon($dark, @(
            [System.Drawing.Point]::new(76, 38),
            [System.Drawing.Point]::new(116, 38),
            [System.Drawing.Point]::new(132, 62),
            [System.Drawing.Point]::new(116, 82),
            [System.Drawing.Point]::new(76, 82),
            [System.Drawing.Point]::new(60, 62)
        ))
        $g.FillEllipse($glass, 74, 38, 44, 28)
        $g.FillEllipse((BrushA 190 255 255 255), 85, 43, 15, 8)
        $g.FillRectangle($mint, 52, 72, 88, 6)
        $g.FillRectangle($pink, 62, 84, 68, 5)
        $g.FillEllipse($mint, 24, 70, 24, 10)
        $g.FillEllipse($mint, 144, 70, 24, 10)
        $g.DrawPolygon($outline, @(
            [System.Drawing.Point]::new(68, 24),
            [System.Drawing.Point]::new(124, 24),
            [System.Drawing.Point]::new(150, 60),
            [System.Drawing.Point]::new(124, 96),
            [System.Drawing.Point]::new(68, 96),
            [System.Drawing.Point]::new(42, 60)
        ))
        $g.DrawLine((Pen 95 255 210 2), 30, 54, 68, 64)
        $g.DrawLine((Pen 95 255 210 2), 162, 54, 124, 64)
        $g.FillPolygon($amber, @(
            [System.Drawing.Point]::new(78, 118),
            [System.Drawing.Point]::new(88, 96),
            [System.Drawing.Point]::new(94, 118)
        ))
        $g.FillPolygon($amber, @(
            [System.Drawing.Point]::new(98, 118),
            [System.Drawing.Point]::new(104, 96),
            [System.Drawing.Point]::new(114, 118)
        ))
        $body.Dispose()
    }
}

Save-DroneShip

function Save-SimpleGalaxyBackground([string] $path, [int] $seed, [int] $theme, [int] $variant) {
    Save-Bmp $path 1280 720 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $random = New-Object System.Random($seed)
        $top = if ($theme -eq 0) { ColorRgb 3 9 24 } elseif ($theme -eq 1) { ColorRgb 11 5 26 } else { ColorRgb 16 7 14 }
        $bottom = if ($theme -eq 0) { ColorRgb 0 1 8 } elseif ($theme -eq 1) { ColorRgb 2 1 10 } else { ColorRgb 3 1 5 }
        $space = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(0, 0, $w, $h)), $top, $bottom, 90
        )
        $g.FillRectangle($space, 0, 0, $w, $h)

        for ($i = 0; $i -lt 620; $i++) {
            $x = $random.Next(0, $w)
            $y = $random.Next(0, $h)
            $size = if ($i % 43 -eq 0) { 3 } elseif ($i % 9 -eq 0) { 2 } else { 1 }
            $star = if ($i % 17 -eq 0) { Brush 255 225 145 } elseif ($i % 5 -eq 0) { Brush 140 220 255 } else { Brush 225 235 255 }
            $g.FillEllipse($star, $x, $y, $size, $size)
        }

        $galaxyX = 390 + $variant * 34
        $galaxyY = 250 + (($variant % 2) * 35)
        $nebulaA = if ($theme -eq 0) { BrushA 38 42 145 255 } elseif ($theme -eq 1) { BrushA 36 150 78 230 } else { BrushA 34 230 95 120 }
        $nebulaB = if ($theme -eq 0) { BrushA 28 115 220 255 } elseif ($theme -eq 1) { BrushA 30 255 88 185 } else { BrushA 26 255 170 80 }
        $core = if ($theme -eq 0) { BrushA 190 220 245 255 } elseif ($theme -eq 1) { BrushA 180 245 220 255 } else { BrushA 175 255 230 175 }

        for ($i = 0; $i -lt 12; $i++) {
            $g.FillEllipse($nebulaA,
                           $galaxyX - 420 + $random.Next(0, 260),
                           $galaxyY - 150 + $random.Next(0, 190),
                           330 + $random.Next(0, 220),
                           70 + $random.Next(0, 95))
            if ($i % 2 -eq 0) {
                $g.FillEllipse($nebulaB,
                               $galaxyX - 360 + $random.Next(0, 300),
                               $galaxyY - 120 + $random.Next(0, 170),
                               250 + $random.Next(0, 190),
                               55 + $random.Next(0, 80))
            }
        }

        $g.FillEllipse($core, $galaxyX - 42, $galaxyY - 42, 84, 84)
        for ($i = 0; $i -lt 7; $i++) {
            $rect = [System.Drawing.Rectangle]::new($galaxyX - 370 + $i * 24,
                                                    $galaxyY - 145 + $i * 10,
                                                    740 - $i * 48,
                                                    290 - $i * 22)
            $penA = if ($theme -eq 0) { Pen 135 210 255 2 } elseif ($theme -eq 1) { Pen 210 150 255 2 } else { Pen 255 190 120 2 }
            $penB = if ($theme -eq 0) { Pen 235 245 255 1 } elseif ($theme -eq 1) { Pen 245 220 255 1 } else { Pen 255 235 185 1 }
            $g.DrawArc($penA, $rect, 198 + $i * 6, 142)
            $g.DrawArc($penB, $rect, 18 + $i * 7, 140)
        }

        $planetCount = 2 + ($variant % 2)
        for ($i = 0; $i -lt $planetCount; $i++) {
            $planetSize = 70 + (($variant + $i * 3) % 4) * 20
            $px = if ($i -eq 0) { 820 + $variant * 18 } elseif ($i -eq 1) { 135 + $variant * 22 } else { 650 - $variant * 14 }
            $py = if ($i -eq 0) { 90 + ($variant % 3) * 22 } elseif ($i -eq 1) { 420 - ($variant % 2) * 45 } else { 505 }
            $main = if (($theme + $i) % 3 -eq 0) { Brush 58 150 220 } elseif (($theme + $i) % 3 -eq 1) { Brush 130 86 205 } else { Brush 215 105 70 }
            $shade = BrushA 110 0 0 20
            $light = BrushA 70 255 255 255
            $g.FillEllipse($main, $px, $py, $planetSize, $planetSize)
            $g.FillEllipse($shade, $px + [int]($planetSize * 0.42), $py + [int]($planetSize * 0.12),
                           [int]($planetSize * 0.48), [int]($planetSize * 0.72))
            $g.FillEllipse($light, $px + [int]($planetSize * 0.18), $py + [int]($planetSize * 0.18),
                           [int]($planetSize * 0.24), [int]($planetSize * 0.18))
            if (($variant + $i) % 2 -eq 0) {
                $g.DrawArc((Pen 220 230 245 2), $px - [int]($planetSize * 0.18),
                           $py + [int]($planetSize * 0.42),
                           [int]($planetSize * 1.35), [int]($planetSize * 0.28), 350, 185)
            }
        }

        $space.Dispose()
    }
}

Save-SimpleGalaxyBackground "assets/fonds/fond_menu.bmp" 9400 0 3
for ($i = 1; $i -le 15; $i++) {
    $theme = [int](($i - 1) / 5)
    $variant = ($i - 1) % 5
    Save-SimpleGalaxyBackground "assets/fonds/fond$i.bmp" (9500 + $i * 71) $theme $variant
}

function Save-PlainSpaceBackground([string] $path, [int] $seed, [int] $theme, [int] $variant) {
    Save-Bmp $path 1280 720 {
        param($g, $w, $h)

        $g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
        $random = New-Object System.Random($seed)
        $top = if ($theme -eq 0) { ColorRgb 2 6 18 } elseif ($theme -eq 1) { ColorRgb 5 4 20 } else { ColorRgb 8 4 12 }
        $bottom = if ($theme -eq 0) { ColorRgb 0 1 7 } elseif ($theme -eq 1) { ColorRgb 1 1 8 } else { ColorRgb 2 0 5 }
        $g.Clear($bottom)
        $space = New-Object System.Drawing.Drawing2D.LinearGradientBrush(
            ([System.Drawing.Rectangle]::new(0, 0, $w, $h)), $top, $bottom, 90
        )
        $g.FillRectangle($space, 0, 0, $w, $h)

        for ($i = 0; $i -lt 760; $i++) {
            $x = $random.Next(0, $w)
            $y = $random.Next(0, $h)
            $size = if ($i % 61 -eq 0) { 3 } elseif ($i % 13 -eq 0) { 2 } else { 1 }
            $star = if ($i % 19 -eq 0) { Brush 255 230 165 } elseif ($i % 7 -eq 0) { Brush 135 205 255 } else { Brush 220 230 245 }
            $g.FillEllipse($star, $x, $y, $size, $size)
        }

        $planetCount = 2 + ($variant % 2)
        for ($i = 0; $i -lt $planetCount; $i++) {
            $planetSize = 55 + (($variant * 17 + $i * 29) % 70)
            $px = if ($i -eq 0) { 760 + (($variant * 57) % 280) } elseif ($i -eq 1) { 80 + (($variant * 41) % 210) } else { 520 + (($variant * 33) % 190) }
            $py = if ($i -eq 0) { 70 + (($variant * 31) % 170) } elseif ($i -eq 1) { 380 + (($variant * 23) % 190) } else { 250 + (($variant * 19) % 260) }
            $base = if (($theme + $i) % 3 -eq 0) { ColorRgb 54 115 190 } elseif (($theme + $i) % 3 -eq 1) { ColorRgb 105 82 165 } else { ColorRgb 170 88 65 }
            $main = Brush $base.R $base.G $base.B
            $shade = BrushA 120 0 0 18
            $light = BrushA 70 255 255 255

            $g.FillEllipse($main, $px, $py, $planetSize, $planetSize)
            $g.FillEllipse($shade,
                           $px + [int]($planetSize * 0.46),
                           $py + [int]($planetSize * 0.10),
                           [int]($planetSize * 0.46),
                           [int]($planetSize * 0.78))
            $g.FillEllipse($light,
                           $px + [int]($planetSize * 0.18),
                           $py + [int]($planetSize * 0.16),
                           [int]($planetSize * 0.20),
                           [int]($planetSize * 0.15))
        }

        $edge = if ($theme -eq 0) { Brush 0 1 7 } elseif ($theme -eq 1) { Brush 1 1 8 } else { Brush 2 0 5 }
        $g.FillRectangle($edge, 0, 0, $w, 2)
        $g.FillRectangle($edge, 0, $h - 2, $w, 2)
        $g.FillRectangle($edge, 0, 0, 2, $h)
        $g.FillRectangle($edge, $w - 2, 0, 2, $h)
        $space.Dispose()
    }
}

Save-PlainSpaceBackground "assets/fonds/fond_menu.bmp" 12000 0 2
for ($i = 1; $i -le 15; $i++) {
    $theme = [int](($i - 1) / 5)
    $variant = ($i - 1) % 5
    Save-PlainSpaceBackground "assets/fonds/fond$i.bmp" (12100 + $i * 53) $theme $variant
}
