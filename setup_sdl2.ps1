$ErrorActionPreference = "Stop"

$sdlVersion = "2.28.5"
$sdlUrl = "https://github.com/libsdl-org/SDL/releases/download/release-$sdlVersion/SDL2-devel-$sdlVersion-VC.zip"
$destDir = Join-Path $PSScriptRoot "external"
$zipPath = Join-Path $destDir "sdl2.zip"
$extractPath = Join-Path $destDir "SDL2_temp"
$finalPath = Join-Path $destDir "SDL2"

Write-Host "Setting up SDL2..."

# Create external directory
if (-not (Test-Path $destDir)) {
    New-Item -ItemType Directory -Path $destDir | Out-Null
    Write-Host "Created $destDir"
}

# Download SDL2
if (-not (Test-Path $finalPath)) {
    Write-Host "Downloading SDL2 from $sdlUrl..."
    Invoke-WebRequest -Uri $sdlUrl -OutFile $zipPath
    
    Write-Host "Extracting..."
    Expand-Archive -Path $zipPath -DestinationPath $extractPath -Force
    
    # Move the inner folder to the final location
    $innerFolder = Get-ChildItem -Path $extractPath -Directory | Select-Object -First 1
    Move-Item -Path $innerFolder.FullName -Destination $finalPath
    
    # Restructure include to be include/SDL2/SDL.h
    $includeDir = Join-Path $finalPath "include"
    $sdl2Dir = Join-Path $includeDir "SDL2"
    New-Item -ItemType Directory -Path $sdl2Dir | Out-Null
    Get-ChildItem -Path $includeDir -File | Move-Item -Destination $sdl2Dir

    
    # Clean up
    Remove-Item -Path $zipPath -Force
    Remove-Item -Path $extractPath -Recurse -Force
    
    Write-Host "SDL2 installed to $finalPath"
}
else {
    Write-Host "SDL2 already exists at $finalPath"
}

Write-Host "Done!"
