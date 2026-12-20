# FL Drum Rack Studio (VST3 для FL Studio)

Это полноценный проект **VST3-плагина на C++ / JUCE 8**, который открывается прямо внутри **FL Studio** (в Channel Rack как инструмент). Внутри все 8 драм-машин:
- **808 Trap** (Hip-Hop / Drill / Rap)
- **909 Techno** (House / Trance / EDM)
- **Boom Bap / Lo-Fi** (MPC / SP-1200)
- **Synthwave 80s** (LinnDrum / Retrowave)
- **DnB / Jungle** (Breakbeat / Liquid)
- **Rock / Indie** (Acoustic Live Kit)
- **Afrobeat / Latin** (Amapiano / Reggaeton)
- **Phonk / Industrial** (Drift / Memphis)

Все параметры (кит, Drive, Filter LP, Reverb, Master, а также Vol/Pitch/Decay каждого пэда) **автоматизируются в FL Studio** и **сохраняются внутри проекта `.flp`**.

---

## Способ 1 (самый простой): получить готовый `.vst3` без установки программ (GitHub Actions)

1. Создайте новый репозиторий на GitHub (например, `fl-drum-rack`).
2. Загрузите туда все файлы из этого архива (включая скрытую папку `.github`).
3. Откройте вкладку **Actions** → выберите **Build VST3 for Windows** → дождитесь зелёной галочки (~3–5 минут).
4. Скачайте артефакт **FLDrumRackStudio-VST3-Windows** и распакуйте папку `FL Drum Rack Studio.vst3`.

## Способ 2: собрать локально на Windows

1. Установите **CMake** и **Visual Studio 2022 Community / Build Tools** (галочка *Desktop development with C++*).
2. Запустите двойным кликом **`build_windows.bat`**.
3. Готовый плагин появится в:
   `build\FLDrumRackStudio_artefacts\Release\VST3\FL Drum Rack Studio.vst3`

---

## Установка в FL Studio

1. Скопируйте папку **`FL Drum Rack Studio.vst3`** в:
   `C:\Program Files\Common Files\VST3\`
2. Откройте FL Studio → **Options → Manage plugins**.
3. Нажмите **Find installed plugins**.
4. Найдите **FL Drum Rack Studio** и нажмите звёздочку (Favorite) — теперь его можно открывать прямо из меню **Channel Rack → +**.
5. **Как играть в Piano Roll**: ноты **C1–G1 (MIDI 36–43)**, а также **C3–G3 (60–67)** и **C4–G4 (72–79)** запускают пэды 1–8.
