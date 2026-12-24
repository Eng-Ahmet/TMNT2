# From the repository root. Rust can be installed system-wide or in build/kora-toolchain.
param([switch]$RuntimeOnly)
$ErrorActionPreference = 'Stop'
$revision = 'faffd2dc33c34cdf9bde7e91ce0ee03bc6c692e4'
if (Test-Path 'build/kora-toolchain/cargo/bin/cargo.exe') {
    $env:CARGO_HOME = "$pwd\build\kora-toolchain\cargo"
    $env:RUSTUP_HOME = "$pwd\build\kora-toolchain\rustup"
    $env:PATH = "$env:CARGO_HOME\bin;$env:PATH"
}
if (!(Get-Command cargo -ErrorAction SilentlyContinue)) { throw 'Install Rust for MSVC with Cargo first.' }
if (!(Test-Path build/kora-framework)) {
    git clone --no-checkout https://github.com/Kora-lang/kora-framework.git build/kora-framework
    if ($LASTEXITCODE) { throw 'Kora clone failed' }
    git -C build/kora-framework checkout --detach $revision
    if ($LASTEXITCODE) { throw 'Kora checkout failed' }
}
if ((git -C build/kora-framework rev-parse HEAD) -ne $revision) { throw 'Check the existing Kora checkout against the pinned revision.' }
$env:CARGO_TARGET_DIR = "$pwd\build\kora-target"
if (!$RuntimeOnly) {
    cargo build --locked --manifest-path build/kora-framework/Cargo.toml -p kora-cli
    if ($LASTEXITCODE) { throw 'Kora build failed' }
    & "$env:CARGO_TARGET_DIR\debug\kora.exe" --version
}
cargo test --locked --release --manifest-path online/Cargo.toml
if ($LASTEXITCODE) { throw 'Session tests failed' }
cargo build --locked --release --manifest-path online/Cargo.toml
if ($LASTEXITCODE) { throw 'Session build failed' }
