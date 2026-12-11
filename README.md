# 2D Material Sandbox (C + raylib)

Symulacja cząstek i materiałów 2D napisana w języku C z użyciem biblioteki raylib oraz systemu budowania CMake.

## Wymagania
- Linux (np. Linux Mint), gcc / clang, cmake, make
- Biblioteki systemowe wymagane przez raylib (m.in. OpenGL, X11, pthread)

## Budowanie i uruchamianie

### Za pomocą skryptów w katalogu scripts/
- ./scripts/build.sh — konfiguracja i kompilacja projektu w CMake
- ./scripts/run.sh — kompilacja (w razie potrzeby) i uruchomienie programu ./sandbox
- ./scripts/clean_build.sh — usunięcie katalogu build/ oraz pliku binarnego ./sandbox

### Bezpośrednio przez CMake
- cmake -B build
- cmake --build build -j$(nproc)
- ./sandbox

## Sterowanie
- 1 — wybór materiału: piasek (MAT_SAND, opada, odbija się na skos i przesypuje przez wodę)
- 2 — wybór materiału: kamień (MAT_STONE, statyczna przeszkoda)
- 3 — wybór materiału: woda (MAT_WATER, spada i rozpływa się na boki)
- 4 — wybór narzędzia: gumka (MAT_EMPTY, usuwa materiały bez naruszania dolnego podłoża)
- LPM (lewy przycisk myszy) — rysowanie wybranym materiałem lub usuwanie gumką
- PPM (prawy przycisk myszy) — szybkie wymazywanie
- Kółko myszy — zmiana rozmiaru pędzla
- P — pauza / wznowienie aktualizacji symulacji
- C — wyczyszczenie planszy do stanu początkowego (z zachowaniem podłoża)
