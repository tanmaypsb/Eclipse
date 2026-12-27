
$ErrorActionPreference = "Stop"

# Eclipse Android dependency setup
# SFML 2.6.2 | ARM64-v8a | Android API 23

$SFMLVersion = "2.6.2"
$SFMLCommit = "5383d2b3948f805af55c9f8a4587ac72ec5981d1"
$NDKVersion = "27.2.12479018"
$CMakeVersion = "3.22.1"

# Resolve project paths
$AndroidRoot = Split-Path -Parent $PSScriptRoot
$DependencyRoot = Join-Path $AndroidRoot ".dependencies"
$SFML = Join-Path $DependencyRoot "SFML-$SFMLVersion"
$BuildDir = Join-Path $SFML "build-android-arm64"

# Resolve Android SDK
$SDK = $env:ANDROID_HOME

if (-not $SDK) {
    $SDK = "$env:LOCALAPPDATA\Android\Sdk"
}

$NDK = "$SDK\ndk\$NDKVersion"
$CMAKE = "$SDK\cmake\$CMakeVersion\bin\cmake.exe"
$NINJA = "$SDK\cmake\$CMakeVersion\bin\ninja.exe"
$Toolchain = "$NDK\build\cmake\android.toolchain.cmake"

# Destination paths
$SFMLTarget = Join-Path $AndroidRoot "app\src\main\cpp\third_party\sfml"
$IncludeTarget = Join-Path $SFMLTarget "include"
$LibraryTarget = Join-Path $SFMLTarget "lib\arm64-v8a"
$JNITarget = Join-Path $AndroidRoot "app\src\main\jniLibs\arm64-v8a"

Write-Host "Eclipse Android dependency setup" -ForegroundColor Cyan

# 1. Validate required tools
Write-Host "[1/6] Checking development tools..."

if (-not (Get-Command git -ErrorAction SilentlyContinue)) {
    throw "Git is not installed or is missing from PATH."
}

foreach ($Path in @($CMAKE, $NINJA, $Toolchain)) {
    if (-not (Test-Path $Path)) {
        throw "Required dependency not found: $Path"
    }
}

# 2. Download pinned SFML source
Write-Host "[2/6] Preparing SFML $SFMLVersion..."

New-Item -ItemType Directory -Force -Path $DependencyRoot | Out-Null

if (-not (Test-Path $SFML)) {
    git clone --depth 1 --branch $SFMLVersion `
        https://github.com/SFML/SFML.git $SFML

    if ($LASTEXITCODE -ne 0) {
        throw "SFML download failed."
    }
}

$ActualCommit = git -C $SFML rev-parse HEAD

if ($LASTEXITCODE -ne 0 -or $ActualCommit -ne $SFMLCommit) {
    throw "Unexpected SFML source revision."
}

$SourceChanges = git -C $SFML status --porcelain --untracked-files=no

if ($LASTEXITCODE -ne 0 -or $SourceChanges) {
    throw "SFML contains modified tracked source files."
}

# 3. Configure SFML for Android
Write-Host "[3/6] Configuring SFML..."

& $CMAKE -S $SFML -B $BuildDir `
    -G Ninja `
    "-DCMAKE_MAKE_PROGRAM=$NINJA" `
    "-DCMAKE_TOOLCHAIN_FILE=$Toolchain" `
    -DANDROID_ABI=arm64-v8a `
    -DANDROID_PLATFORM=android-23 `
    -DANDROID_STL=c++_shared `
    -DCMAKE_BUILD_TYPE=Release `
    -DBUILD_SHARED_LIBS=ON `
    -DSFML_BUILD_AUDIO=ON `
    -DSFML_BUILD_NETWORK=ON `
    -DSFML_BUILD_EXAMPLES=OFF `
    -DSFML_BUILD_TEST_SUITE=OFF

if ($LASTEXITCODE -ne 0) {
    throw "SFML configuration failed."
}

# 4. Cross-compile SFML
Write-Host "[4/6] Building SFML..."

& $CMAKE --build $BuildDir --parallel 4

if ($LASTEXITCODE -ne 0) {
    throw "SFML compilation failed."
}

# 5. Install dependencies into Eclipse
Write-Host "[5/6] Copying headers and libraries..."

foreach ($Directory in @($IncludeTarget, $LibraryTarget, $JNITarget)) {
    New-Item -ItemType Directory -Force -Path $Directory | Out-Null
}

Copy-Item "$SFML\include\SFML" `
    $IncludeTarget -Recurse -Force

$NativeLibraries = @(
    "libsfml-system.so",
    "libsfml-window.so",
    "libsfml-graphics.so",
    "libsfml-activity.so",
    "libsfml-main.a"
)

foreach ($Library in $NativeLibraries) {
    Copy-Item "$BuildDir\lib\$Library" `
        $LibraryTarget -Force
}

$RuntimeLibraries = @(
    "libsfml-audio.so",
    "libsfml-network.so"
)

foreach ($Library in $RuntimeLibraries) {
    Copy-Item "$BuildDir\lib\$Library" `
        $JNITarget -Force
}

Copy-Item "$SFML\extlibs\libs-android\arm64-v8a\libopenal.so" `
    $JNITarget -Force

Copy-Item "$SFML\license.md" `
    "$SFMLTarget\LICENSE.md" -Force

# 6. Verify installed dependencies
Write-Host "[6/6] Verifying dependencies..."

foreach ($Library in $NativeLibraries) {
    if (-not (Test-Path "$LibraryTarget\$Library")) {
        throw "Missing dependency: $Library"
    }
}

foreach ($Library in ($RuntimeLibraries + "libopenal.so")) {
    if (-not (Test-Path "$JNITarget\$Library")) {
        throw "Missing runtime dependency: $Library"
    }
}

if (-not (Test-Path "$IncludeTarget\SFML\Graphics.hpp")) {
    throw "SFML headers are missing."
}

Write-Host ""
Write-Host "SFML setup completed successfully." -ForegroundColor Green
Write-Host "You can now build Eclipse using gradlew.bat assembleDebug."
