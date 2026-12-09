param([Parameter(Mandatory=$true)][string]$MibHmi,[Parameter(Mandatory=$true)][string]$JdkBin,[string]$OutputDirectory)
$ErrorActionPreference='Stop'
$root=$PSScriptRoot
if(-not $OutputDirectory){$OutputDirectory=Join-Path $root 'build-rgi-only'}
if(Test-Path -LiteralPath $OutputDirectory){throw 'Output directory already exists; choose a fresh directory'}
$classes=Join-Path $OutputDirectory 'classes'
New-Item -ItemType Directory -Path $classes -Force | Out-Null
$names=@('RgiOnlyActivator','RgiOnlyStateReader','RgiSettings','RgiSettingsMenu','Snapshot','LaneData','Maneuver','Publisher','Guard','Stage')
$sources=@($names | ForEach-Object {Join-Path $root "src/mst2/eu/cluster/$_.java"})
& (Join-Path $JdkBin 'javac.exe') -source 1.3 -target 1.3 -nowarn -encoding UTF-8 -cp $MibHmi -d $classes $sources
if($LASTEXITCODE){throw 'RGI-only Java compilation failed'}
$jar=Join-Path $OutputDirectory 'delphi-rgi-only-hmi-dev.jar'
& (Join-Path $JdkBin 'jar.exe') cfm $jar (Join-Path $root 'manifest-rgi-only.mf') -C $classes .
if($LASTEXITCODE){throw 'RGI-only JAR build failed'}
Write-Output $jar
