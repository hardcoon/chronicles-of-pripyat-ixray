# Исходники движка Chronicles of Pripyat

Снимок исходников **IX-Ray Modified [eng-327]** для игрового обновления **2026.12.20-dev.149**.

В [исходниках движка](engine/) синхронизированы отрисовка инвентаря и очистка ячеек при обыске тайников. Добавлен [регрессионный тест](engine/tests/inventory_lifetime327_tests.py). Основа — eng-324 с исправлениями памяти монстров, загрузки DDS и запуска MiniOS. Сохранены настройки травы SSS, поддержка кириллицы в именах автосохранений и кэша коллизий размером больше 2 ГиБ.

[Игровые обновления и лаунчер](https://github.com/hardcoon/chronicles-of-pripyat-ixray/releases/tag/dev-2026.08.26.1) поставляются отдельно.

### Сборка для Windows x64

Для сборки используйте MSVC 14.44.35207, Windows SDK 10.0.26100.0 и CMake 3.31.6. Установите Visual Studio 2022 с компонентами для разработки на C++, Git и CMake. Команды ниже выполняются в PowerShell из корня этого снимка. При первом конфигурировании CMake загружает зависимости из NuGet и GitHub.

```powershell
Set-Location engine
git clone --no-checkout https://github.com/ForserX/luabind-latest.git dep/luabind
git -C dep/luabind checkout --detach 128ba59572e508f0c550f4ff8a5235c07c77de3d
$luabind = (Resolve-Path dep/luabind).Path
cmake --preset Engine-x64-Windows "-DFETCHCONTENT_SOURCE_DIR_LUABIND=$luabind"
cmake --build --preset Engine-x64-Windows-Release --target xrGame xrSound
cmake --build --preset Engine-x64-Windows-RelWithDebInfo --target xrEngine xrCore xrAbstractions xrUI xrRender_R1 xrRender_R2 xrRender_R4 xrNetServer xrParticles xrPhysics xrScripts
```

Для R4 и xrAbstractions сохраняйте RelWithDebInfo/DEBUG_DRAW compositor; Game и Sound собираются в Release. Временные диагностические probes в снимок не входят.

Версия SDL закреплена в CMake как `release-3.2.22`. Для дополнительных утилит компиляции уровней `xrLC` и `xrLC_Light` поместите два файла из [SDK исходной ревизии IX-Ray](https://github.com/ixray-team/ixray-1.6-stcop/tree/955cc805fd8e5609389598b57dff765fbc205b29/sdk) в `engine/sdk/libraries/x64/meshoptimizer.lib` и `engine/sdk/binaries/x64/meshoptimizer.dll`.

### Происхождение кода

За основу взята [ревизия IX-Ray 1.6 STCoP](https://github.com/ixray-team/ixray-1.6-stcop/tree/955cc805fd8e5609389598b57dff765fbc205b29). Снимок eng-327 опубликован отдельно от игровых пакетов. Шейдеры движка находятся в [`engine/gamedata/shaders/`](engine/gamedata/shaders/). Дополнительные игровые настройки, аддоны и их переопределения поставляются с самой игрой.

Авторские уведомления IX-Ray и сторонних библиотек сохранены в исходных файлах. [Лицензия IX-Ray](engine/doc/LICENSE.rus.md) · [Участники проекта](engine/doc/CONTRIBUTORS.rus.md)

Build source: `72c7ecd63d4dfe3b145861498530e373be0819e5`.
