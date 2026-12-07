<#
.SYNOPSIS
Compila y prueba un tema de C dentro de Docker, con gcc y AddressSanitizer.

.DESCRIPTION
Smart App Control de Windows bloquea los .exe que compilás vos, así que este
script corre test.sh en un contenedor Linux. Necesita Docker Desktop abierto.
La primera vez descarga la imagen gcc:14 (tarda unos minutos).

.EXAMPLE
.\test.ps1 04-pointers
Todas las pruebas del tema, con tu código.

.EXAMPLE
.\test.ps1 04-pointers ej3 ej4
Sólo los ejercicios 3 y 4.

.EXAMPLE
.\test.ps1 04-pointers -Solutions
La solución de referencia.
#>
param(
    [Parameter(Mandatory = $true, Position = 0)]
    [string]$Topic,

    [switch]$Solutions,

    [Parameter(ValueFromRemainingArguments = $true)]
    [string[]]$Only
)

# Acepta "04-pointers", ".\04-pointers\" o "exams\1-agenda".
$name = ($Topic -replace '\\', '/').TrimEnd('/') -replace '^\./', ''
$arguments = @($name)
if ($Solutions) { $arguments += '--solutions' }
if ($Only) { $arguments += $Only }

$previousEncoding = [Console]::OutputEncoding
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
try {
    docker run --rm -v "${PSScriptRoot}:/work" -w /work gcc:14 sh test.sh @arguments
    $code = $LASTEXITCODE
}
finally {
    [Console]::OutputEncoding = $previousEncoding
}
exit $code
