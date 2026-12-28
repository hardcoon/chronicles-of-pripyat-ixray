## 2026.12.28-dev.157

### Добавлено

- У сталкеров пяти группировок появилось задание «Вещь из тайника». Заказчик попросит вернуть КПК, флешку, папку с документами или кейс. Остальное содержимое тайника можно забрать себе. Награда зависит от расстояния до тайника.
- В «Узле-4» появилась настенная доска «Рейтинг сталкеров» за 1 000 руб. На ней видны десять лучших сталкеров сети, их ранги и игровая дата. Доставка занимает один игровой час.
- По клавише Home открывается общее меню интерьера с вкладками «Импорт и экспорт», «Рядом» и «Свет». Можно найти предмет даже за преградой, переместить его, вернуть в инвентарь или удалить с подтверждением. При сохранении интерьера видно, сколько предметов попадает в выбранный радиус.
- В настройках звука появилась отдельная громкость выброса — от криков ворон до отбоя. При 100% сохраняется прежняя громкость.
- В разделе «Изображение» → «Дополнительно» можно включить летающих насекомых. По умолчанию они выключены.
- На плане бара «Ракета» виден баланс игрока. Сумма обновляется сразу после покупки улучшения.

### Изменено

- Спутники на заданиях сопровождения теперь могут бежать спринтом, а на остановках убирают оружие. Заказы на сопровождение и доставку посылок встречаются реже.
- Выровнена радиация артефактов на поясе. Артефакт с −2 компенсирует два артефакта с +1 с запасом 2%.

### Исправлено

- В «Ракете» стало меньше подтормаживаний при смене поз и начале реплик посетителей. Вдали от бара снизилась нагрузка от проверок гостей.
- В меню интерьера исправлено положение полос прокрутки. Ползунки расписания света доступны сразу после включения расписания.
- Уточнены описания девяти артефактов: теперь в них различаются собственный фон, выведение радиации и защита от внешнего облучения.

Движок обновлён до eng-333. Новая игра не нужна. После обновления полностью перезапустите игру.

<details>
<summary>Файлы локализации — 2026.12.28-dev.157</summary>

Обновлены тексты заданий, предметов, настроек и интерфейса. Удалённых файлов нет.

- A `gamedata/configs/text/chs/st_pf_emission_volume.xml`
- A `gamedata/configs/text/cze/st_pf_emission_volume.xml`
- A `gamedata/configs/text/eng/st_pf_emission_volume.xml`
- A `gamedata/configs/text/eng/st_pf_insects.xml`
- A `gamedata/configs/text/fra/st_pf_emission_volume.xml`
- A `gamedata/configs/text/ger/st_pf_emission_volume.xml`
- A `gamedata/configs/text/ita/st_pf_emission_volume.xml`
- A `gamedata/configs/text/pol/st_pf_emission_volume.xml`
- A `gamedata/configs/text/rus/st_pf_emission_volume.xml`
- A `gamedata/configs/text/rus/st_pf_insects.xml`
- A `gamedata/configs/text/spa/st_pf_emission_volume.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/chs/st_pf_hf_board.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/cze/st_pf_hf_board.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_board.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/fra/st_pf_hf_board.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/ger/st_pf_hf_board.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/ita/st_pf_hf_board.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/pol/st_pf_hf_board.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_board.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/spa/st_pf_hf_board.xml`
- M `ixr_addons/~pf-chs/configs/text/chs/st_lz_nlc_natural_artifacts.xml`
- A `ixr_addons/~pf-chs/configs/text/chs/st_pf_paq_items.xml`
- M `ixr_addons/~pf-chs/configs/text/chs/st_pf_paq.xml`
- A `ixr_addons/~pf-interiors/configs/text/chs/st_pf_interior_tabs.xml`
- A `ixr_addons/~pf-interiors/configs/text/cze/st_pf_interior_tabs.xml`
- A `ixr_addons/~pf-interiors/configs/text/eng/st_pf_interior_tabs.xml`
- A `ixr_addons/~pf-interiors/configs/text/fra/st_pf_interior_tabs.xml`
- A `ixr_addons/~pf-interiors/configs/text/ger/st_pf_interior_tabs.xml`
- A `ixr_addons/~pf-interiors/configs/text/ita/st_pf_interior_tabs.xml`
- A `ixr_addons/~pf-interiors/configs/text/pol/st_pf_interior_tabs.xml`
- A `ixr_addons/~pf-interiors/configs/text/rus/st_pf_interior_tabs.xml`
- A `ixr_addons/~pf-interiors/configs/text/spa/st_pf_interior_tabs.xml`
- A `ixr_addons/~pf-pa-quests/configs/text/eng/st_pf_paq_items.xml`
- M `ixr_addons/~pf-pa-quests/configs/text/eng/st_pf_paq.xml`
- A `ixr_addons/~pf-pa-quests/configs/text/rus/st_pf_paq_items.xml`
- M `ixr_addons/~pf-pa-quests/configs/text/rus/st_pf_paq.xml`
- M `ixr_addons/~rkt-fit/configs/text/eng/st_pf_rkt_stages.xml`
- M `ixr_addons/~rkt-fit/configs/text/rus/st_pf_rkt_stages.xml`
- M `ixr_addons/zz_main/configs/text/eng/st_lz_nlc_natural_artifacts.xml`
- M `ixr_addons/zz_main/configs/text/rus/st_lz_nlc_natural_artifacts.xml`

</details>
