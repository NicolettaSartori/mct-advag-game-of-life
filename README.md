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
cmake --build build-docker && ./build-docker/ConwaysGameOfLife --mode visual --input TestData/medium/input.bin --fps 1000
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

## Programm starten

```bash
./build-docker/ConwaysGameOfLife --mode visual --input TestData/easy/input.bin --fps 10 [--wrap]
./build-docker/ConwaysGameOfLife --mode perf --input TestData/easy/input.bin --steps 100 --output /tmp/result.bin [--wrap]
```

Steuerung im Visual-Modus: `Space` Pause, `→`/`N` Einzelschritt (pausiert), `↑`/`↓` Geschwindigkeit
verdoppeln/halbieren, Mausrad Zoom, linke Maustaste ziehen = Verschieben, `Home` Ansicht zurücksetzen,
`Esc`/`Q` Beenden. `--fps` ist die Anzahl Generationen pro Sekunde.
