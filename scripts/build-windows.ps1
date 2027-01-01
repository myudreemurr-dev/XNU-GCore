$ErrorActionPreference = "Stop"

function Require-Command([string]$Name, [string]$Hint) {
    if (-not (Get-Command $Name -ErrorAction SilentlyContinue)) {
        throw "$Name introuvable. $Hint"
    }
}

Require-Command "arm-none-eabi-gcc" "Installe GNU Arm Embedded Toolchain et ajoute son dossier bin au PATH."
Require-Command "make" "Installe GNU Make (par exemple via MSYS2) et ajoute-le au PATH."

Write-Host "[XNU-GCore] Toolchain :"
arm-none-eabi-gcc --version | Select-Object -First 1
make --version | Select-Object -First 1

Write-Host "[XNU-GCore] Compilation du smoke-test ARMv7 Cortex-A7..."
make clean
if ($LASTEXITCODE -ne 0) { throw "make clean a échoué ($LASTEXITCODE)." }

make
if ($LASTEXITCODE -ne 0) { throw "Compilation échouée ($LASTEXITCODE)." }

Write-Host "[XNU-GCore] Vérification de l'ELF..."
arm-none-eabi-readelf -h -S build/xnu-gcore-smoke.elf
if ($LASTEXITCODE -ne 0) { throw "readelf a échoué ($LASTEXITCODE)." }

Write-Host ""
Write-Host "Build terminé : build/xnu-gcore-smoke.elf"
Write-Host "Ceci est un ELF de test, PAS une image Odin et PAS un noyau flashable."
