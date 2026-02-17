# amiup

CLI tool to quickly check if your web apps are up and returning HTTP 200.

## Install

Download a prebuilt binary from [Releases](../../releases/latest):

```bash
# macOS (Apple Silicon)
curl -sSL https://github.com/USER/amiup/releases/latest/download/amiup-macos-arm64 -o amiup && chmod +x amiup

# Linux (x86_64)
curl -sSL https://github.com/USER/amiup/releases/latest/download/amiup-linux-x86_64 -o amiup && chmod +x amiup

# Windows (PowerShell)
curl -o amiup.exe https://github.com/USER/amiup/releases/latest/download/amiup-windows-x86_64.exe
```

Or build from source (see below).

## Setup

Create a config file at `~/.amiup/sites.conf`:

```bash
mkdir -p ~/.amiup
cat > ~/.amiup/sites.conf << 'EOF'
# One site per line: Name | URL
Production App | https://app.example.com
Staging        | https://staging.example.com
API Health     | https://api.example.com/health
EOF
```

- Lines starting with `#` and blank lines are ignored
- `|` separates the display name from the URL
- If no `|` is found, the whole line is used as both name and URL

## Usage

```bash
# Check sites from default config (~/.amiup/sites.conf)
amiup

# Use a different config file
amiup /path/to/other.conf
```

Output:

```
Checking 3 site(s)...

  [UP]   Production App — HTTP 200
  [UP]   Staging — HTTP 200
  [DOWN] API Health — Could not establish connection

2/3 sites UP
```

- `[UP]` (green) — site returned HTTP 200
- `[DOWN]` (red) — non-200 status or connection error

Exit code is `0` if all sites are up, `1` if any are down.

All sites are checked concurrently with a 5-second timeout per site.

## Build from Source

Requires CMake 3.20+, a C++17 compiler, and OpenSSL.

```bash
# Install OpenSSL
# macOS:  brew install openssl
# Ubuntu: sudo apt install libssl-dev

# Debug build
cmake --preset debug
cmake --build build/debug

# Release build (optimized)
cmake --preset release
cmake --build build/release

# Sanitizer build (ASan + UBSan)
cmake --preset sanitize
cmake --build build/sanitize
```

## License

MIT
