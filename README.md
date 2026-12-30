# Исходники движка Chronicles of Pripyat

Снимок исходников **IX-Ray Modified [eng-385]** для игрового обновления **2026.12.31-dev.162**.

При открытии рюкзака игрока движок размещает записки с флагом `inv_sort_last` после остальных предметов. Размер записок остаётся 2×1. Перетаскивание и добавление вещей в открытом рюкзаке не вызывают пересортировку.

Для dev.160 и dev.161 использовался [eng-357](https://github.com/hardcoon/chronicles-of-pripyat-ixray/tree/02aa4019354752360849b0e89c85c13ed5c95933), для dev.159 — [eng-350](https://github.com/hardcoon/chronicles-of-pripyat-ixray/tree/526e44dbe3b24d13741fd3f1d71ba5ca08e9b146), для dev.158 — [eng-346](https://github.com/hardcoon/chronicles-of-pripyat-ixray/tree/8cfb6a93d60ea86d8b44f69731aeacf39a8f7e35).

В eng-334–346 оптимизирована отрисовка статических объектов, деревьев и дальних зданий в R4. Часть переходов удалённых отрядов A-Life в активное состояние распределена между кадрами.

Для генерации геометрии дальних зданий используется [pf_hlod.py](engine/tools/pf_hlod.py), NumPy и meshoptimizer из SDK. Файлы уровня `level.pfhlod`, `level.pfhom` и шейдеры деревьев (SSS / ascii1457) входят в поставку игры.

Для dev.157 использовался [eng-333](https://github.com/hardcoon/chronicles-of-pripyat-ixray/tree/8ab6f28b56b1824c54a91bcdcf6453c73384084a).

В eng-332 появилась отдельная громкость выброса (`snd_volume_emission`, от 0 до 1). Исходная громкость сохраняется при 1. В eng-333 восстановлено использование кэша проверок видимости после расчистки бара «Ракета».

Для dev.156 использовался [eng-331](https://github.com/hardcoon/chronicles-of-pripyat-ixray/tree/5b96cf53d0344c8c5435f2a610769846b2071431).

При поездке на машине движок ищет место для парковки в радиусе 150 м от маяка. Радиус задаётся параметром `vehicle_parking_radius` в разделе `[travel]` файла `ixr_addons/~pf-travel/configs/pf_travel.ltx`. Допустимые значения — от 5 до 500 м. После изменения перезапустите игру.

Для dev.153–155 использовался [eng-330](https://github.com/hardcoon/chronicles-of-pripyat-ixray/tree/d44c3055d07700c31cb7a773a36477622a91c32a).

В [исходниках движка](engine/) сохранены исправления eng-327, включая [регрессионный тест обыска тайников](engine/tests/inventory_lifetime327_tests.py). Для бара «Ракета» добавлены маска статической геометрии и коллизий (eng-328), неподвижные составные объекты и фильтры столкновений для сидящих персонажей (eng-329). В eng-330 при проходе игрока рядом с закреплёнными участниками сцены движок пропускает ненужные переключения ограничителей движения.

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

За основу взята [ревизия IX-Ray 1.6 STCoP](https://github.com/ixray-team/ixray-1.6-stcop/tree/955cc805fd8e5609389598b57dff765fbc205b29). Снимок eng-346 опубликован отдельно от игровых пакетов. Шейдеры движка находятся в [`engine/gamedata/shaders/`](engine/gamedata/shaders/). Дополнительные игровые настройки, аддоны и их переопределения поставляются с самой игрой.

Авторские уведомления IX-Ray и сторонних библиотек сохранены в исходных файлах. [Лицензия IX-Ray](engine/doc/LICENSE.rus.md) · [Участники проекта](engine/doc/CONTRIBUTORS.rus.md)

Build source: `4a8cca8b7b1b2656e0248eed9044d7f041b879f1`.
