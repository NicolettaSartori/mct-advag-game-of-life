# GameOfLife

Conway's Game of Life mit C++23 und SFML 3.1.0.

## Docker-Setup

### Voraussetzungen

- Windows 11 mit Docker Desktop (WSL2-Backend)
- WSLg (Teil von Windows 11), damit das SFML-Fenster angezeigt wird

### Image bauen

```powershell
docker compose build
```

### App starten

```powershell
docker compose run --rm app
```

### Entwicklungsumgebung (Quellcode als Volume)

Shell im Dev-Container öffnen:

```powershell
docker compose run --rm dev
```

Darin bauen und starten:

```bash
cmake -S . -B build-docker -G Ninja
cmake --build build-docker
./build-docker/ConwaysGameOfLife
```

### Headless (ohne Fenster)

```powershell
docker compose run --rm dev xvfb-run -a ./build-docker/ConwaysGameOfLife
```

### Hinweise

- Die Meldung `Setting vertical sync not supported` ist harmlos: Im Container
  rendert Mesa per Software (kein VSync). Am besten `setFramerateLimit(...)` nutzen.
- Bei `Failed to open X11 display` läuft WSLg nicht oder Docker Desktop nutzt
  nicht das WSL2-Backend.
