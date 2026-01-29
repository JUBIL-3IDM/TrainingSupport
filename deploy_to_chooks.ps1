# Deploy TrainingSupport3idm to Mastercam chooks folder
# Run this script as Administrator

$chooksPath = "C:\Program Files\Mastercam 2026\chooks"
$addinFolder = "$chooksPath\TrainingSupport3idm"

Write-Host "Deploying TrainingSupport3idm to chooks..." -ForegroundColor Cyan

# Create folder
New-Item -ItemType Directory -Path $addinFolder -Force | Out-Null
Write-Host "Created folder: $addinFolder" -ForegroundColor Green

# Copy DLLs
$dlls = @(
    "W:\TrainingSupport3idm\x64\Release\TrainingSupport3idm.AddIn.dll",
    "W:\TrainingSupport3idm\x64\Release\TrainingSupport3idm.Controllers.dll",
    "W:\TrainingSupport3idm\x64\Release\TrainingSupport3idm.ViewModels.dll",
    "W:\TrainingSupport3idm\TrainingSupport3idm.UI\bin\x64\Release\net48\TrainingSupport3idm.UI.dll"
)

foreach ($dll in $dlls) {
    if (Test-Path $dll) {
        Copy-Item $dll $addinFolder -Force
        Write-Host "Copied: $(Split-Path $dll -Leaf)" -ForegroundColor Green
    } else {
        Write-Host "NOT FOUND: $dll" -ForegroundColor Red
    }
}

# Copy FT file to chooks root
$ftFile = "W:\TrainingSupport3idm\TrainingSupport3idm.AddIn\TrainingSupport3idm.AddIn.ft"
Copy-Item $ftFile $chooksPath -Force
Write-Host "Copied: TrainingSupport3idm.AddIn.ft" -ForegroundColor Green

# Update FT file path for chooks location
$ftContent = @"
# -------------------------------------------
# Mastercam C++ Add-In Function Table File
#
# TrainingSupport3idm.AddIn.FT
# -------------------------------------------

APPLICATION "TrainingSupport3idm"

# Point to the locations of your function and resource libraries.
FUNC_DLL "TrainingSupport3idm\TrainingSupport3idm.AddIn.dll"

# The CATEGORY defines the name of the category your C-Hook add-in.
CATEGORY "Training Support"

# The FUNCTION CPP block specifies the name of your entry point function
FUNCTION CPP "ShowPanel"
 TIP  "Open Training Support Parts Browser"
END_FUNCTION
"@

Set-Content -Path "$chooksPath\TrainingSupport3idm.AddIn.ft" -Value $ftContent
Write-Host "Updated FT file path" -ForegroundColor Green

Write-Host "`nDeployment complete!" -ForegroundColor Cyan
Write-Host "Restart Mastercam and look for 'Training Support' category" -ForegroundColor Yellow
Write-Host "`nPress Enter to close..."
Read-Host
