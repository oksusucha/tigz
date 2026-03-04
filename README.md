# tigz

Custom compression format — C reference implementation.

## Prerequisites

### macOS
```bash
xcode-select --install
brew install cmake
```

### Ubuntu / Debian
```bash
sudo apt update
sudo apt install build-essential cmake
```

### Fedora / RHEL
```bash
sudo dnf groupinstall "Development Tools"
sudo dnf install cmake
```

### Arch Linux
```bash
sudo pacman -S base-devel cmake
```

## Build
```bash
git clone <repo-url> && cd tigz
make
```

## Test
```bash
make test
```

## Coverage
```bash
make coverage
```
