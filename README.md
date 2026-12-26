# Champeta Studio Pro (VST3 / AU / Standalone)

![Champeta Studio Pro UI](assets/ChampetaStudioPro_UI.jpg)

Plugin universal en C++ con JUCE para generar instrumentales completas de **3 a 4 minutos (104 compases)** de **champeta urbana y criolla**, con 6 pistas MIDI independientes editables en cualquier DAW y reproductor de *samples* WAV integrado.

## Cómo compilar automáticamente en GitHub (sin instalar nada)
1. Crea un repositorio nuevo en **GitHub**.
2. Sube todo el contenido de este ZIP (incluyendo la carpeta `.github/workflows/build.yml`).
3. Ve a la pestaña **Actions** en GitHub: se compilará automáticamente el plugin `.vst3` para **Windows** y **macOS**.
4. Cuando termine en verde, descarga tu plugin listo desde la sección **Artifacts**.

## Pistas incluidas
1. **Guitarra Soukous** (Canal 1)
2. **Bajo Sincopado** (Canal 2)
3. **Güiro** (Canal 10, nota 70)
4. **Percusión / Campana** (Canal 10: Kick 36, Snare/Patacón 38, Campana 56)
5. **Coros / Sinte** (Canal 3)
6. **FX / Transiciones** (Canal 4)

## Banco de samples opcional
Para que el plugin reproduzca audio directamente, carga una carpeta con:
`kick.wav`, `snare.wav`, `cowbell.wav`, `guiro.wav`, `guitar.wav`, `bass.wav`, `synth.wav`, `fx.wav`.
