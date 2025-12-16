$ErrorActionPreference = "Stop"

$glewVersion = "2.2.0"
$glewUrl = "https://github.com/nigels-com/glew/releases/download/glew-$glewVersion/glew-$glewVersion-win32.zip"
$destDir = Join-Path $PSScriptRoot "external"
$zipPath = Join-Path $destDir "glew.zip"
$extractPath = Join-Path $destDir "glew_temp"
$finalPath = Join-Path $destDir "glew"

Write-Host "Setting up GLEW $glewVersion..."

# Create external directory
if (-not (Test-Path $destDir)) {
    New-Item -ItemType Directory -Path $destDir | Out-Null
    Write-Host "Created $destDir"
}

# Download GLEW
if (-not (Test-Path $finalPath)) {
    Write-Host "Downloading GLEW from $glewUrl..."
    Invoke-WebRequest -Uri $glewUrl -OutFile $zipPath
    
    Write-Host "Extracting..."
    Expand-Archive -Path $zipPath -DestinationPath $extractPath -Force
    
    # Move the inner folder to the final location
    $innerFolder = Get-ChildItem -Path $extractPath -Directory | Select-Object -First 1
    Move-Item -Path $innerFolder.FullName -Destination $finalPath
    
    # Clean up
    Remove-Item -Path $zipPath -Force
    Remove-Item -Path $extractPath -Recurse -Force
    
    Write-Host "GLEW installed to $finalPath"
}
else {
    Write-Host "GLEW already exists at $finalPath"
}

Write-Host "Done!"
