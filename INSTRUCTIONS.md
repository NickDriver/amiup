# GitHub Actions Release Instructions

This project includes a GitHub Actions workflow that automatically builds binaries for macOS, Linux, and Windows and publishes them as a GitHub Release.

## Prerequisites

- A GitHub repository with this project pushed to it
- No additional secrets or configuration needed — the workflow uses the default `GITHUB_TOKEN`

## How It Works

The workflow (`.github/workflows/release.yml`) triggers on version tags (`v*`). It runs a build matrix across three platforms:

| Platform | Runner | Compiler | OpenSSL Source |
|----------|--------|----------|----------------|
| macOS | `macos-latest` | Apple Clang | Homebrew |
| Linux | `ubuntu-latest` | GCC | apt (`libssl-dev`) |
| Windows | `windows-latest` | MSVC | vcpkg |

Each build produces a named binary (`amiup-macos-arm64`, `amiup-linux-x86_64`, `amiup-windows-x86_64.exe`). After all builds succeed, a release job creates a draft GitHub Release with all three binaries attached.

## Step-by-Step: Creating a Release

### 1. Push your code to GitHub

```bash
git remote add origin https://github.com/YOUR_USER/amiup.git
git push -u origin main
```

### 2. Tag a version

```bash
git tag v1.0.0
```

Use [semantic versioning](https://semver.org/): `v1.0.0`, `v1.1.0`, `v2.0.0`, etc.

### 3. Push the tag

```bash
git push origin v1.0.0
```

This triggers the GitHub Actions workflow.

### 4. Monitor the build

Go to your repository on GitHub and click the **Actions** tab. You should see a workflow run named after your tag. The build takes roughly 2–3 minutes.

### 5. Publish the release

Once all jobs succeed:

1. Go to **Releases** in your repository (or Code tab → Releases on the right sidebar)
2. You'll see a **draft release** created by the workflow
3. The three platform binaries are already attached
4. Edit the release notes if desired
5. Click **Publish release**

### 6. Share download links

After publishing, users can download binaries directly:

```
https://github.com/YOUR_USER/amiup/releases/latest/download/amiup-macos-arm64
https://github.com/YOUR_USER/amiup/releases/latest/download/amiup-linux-x86_64
https://github.com/YOUR_USER/amiup/releases/latest/download/amiup-windows-x86_64.exe
```

## Releasing a New Version

Repeat steps 2–5 with a new tag:

```bash
git tag v1.1.0
git push origin v1.1.0
```

Each tag push creates a new workflow run and a new draft release.

## Troubleshooting

### Build fails on Windows

The Windows build uses vcpkg to install OpenSSL. If it fails, check that the vcpkg path in the workflow (`C:/vcpkg`) matches the runner's vcpkg installation. GitHub-hosted runners include vcpkg at this path by default.

### Build fails on macOS

The macOS build installs OpenSSL via Homebrew. If `find_package(OpenSSL)` fails, the Homebrew prefix may have changed. Check `brew --prefix openssl` on a macOS runner and update the workflow if needed.

### Release not appearing

The workflow creates a **draft** release. You must manually publish it from the Releases page. If you want automatic publishing, change `draft: true` to `draft: false` in the workflow file.

### Updating an existing release

If you need to re-run a build for the same tag, delete the tag and release first:

```bash
# Delete remote tag
git push origin :refs/tags/v1.0.0

# Delete local tag
git tag -d v1.0.0

# Re-tag and push
git tag v1.0.0
git push origin v1.0.0
```

Then delete the draft release from the GitHub UI before the new workflow creates another one.
