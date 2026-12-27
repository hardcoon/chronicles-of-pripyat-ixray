## 2026.12.27-dev.153

### Бар «Ракета»

- В Калибри ОС можно узнать о заброшенной барже на Северном острове. На ней можно открыть свой бар: обустроить палубу и крышу, выбрать бармена, нанять техника и охрану, наладить поставки и пригласить знакомых сталкеров.
- Гости занимают места по мере подъёма на палубу, не дожидаясь всего отряда. В полностью обустроенном баре 21 место.
- При включённой псевдо A-Life раз в 15 игровых минут открытый бар приглашает одиночек и целые отряды. Бар старается заполнить хотя бы половину купленных мест, учитывая тех, кто уже в пути. Это не предел: остальные места тоже могут занять гости.
- Вне зоны симуляции самостоятельные посетители добираются до бара втрое быстрее. Приглашения IRC и задания сохраняют приоритет.

### Шашки и нарды

- Установите улучшение «Нарды и шашки», чтобы сыграть с барменом за стойкой или с посетителем на ковре у дивана.
- Выбранная фишка плавно поднимается над доской: в шашках — на 10,8 мм, в нардах — на 16,2 мм. Если фишки стоят стопкой, поднимается верхняя.
- Под выбранной фишкой появляется цветной круг с мягкой заливкой и ярким краем. Доступны три цвета. Возможные ходы по-прежнему отмечены кольцами.

### Задания сталкеров

- За доставку посылки теперь платит получатель. Он предлагает две награды на выбор. Если закрыли разговор после передачи посылки, за наградой можно вернуться.
- Обычные и IRC-сталкеры при сопровождении больше не задерживаются из-за обыска тел или старого таймера после загрузки. Отставшего спутника можно найти по метке в КПК.
- Посетителей «Ракеты» и тех, кто направляется в бар, больше не выбирают для новых заданий на сопровождение, спасение или ликвидацию. Уже взятые задания сохраняют прежние цели.

### Движок

IX-Ray Modified обновлён до eng-330. Обновлены геометрия и столкновения на барже, физика стационарной мебели и проход рядом с сидящими гостями.

Новая игра не нужна. После обновления полностью перезапустите игру. Сохраните отдельный сейв перед первым посещением бара, если планируете вернуться на старую версию.

### Авторы

Обустройство «Ракеты» и адаптация для Chronicles of Pripyat 4.26 IX-Ray — Hardcoon. HD-модель Бармена и комплект материалов — Nestandart_5443, HD Pack SoC. Основа модели Ашота — hater8, H8 Classic Pack COP 1.1. Исходные игровые материалы, включая модели, анимации, голоса и радио, — S.T.A.L.K.E.R. «Тень Чернобыля» и «Чистое небо», GSC Game World и соответствующие правообладатели.

Raketa bar system and adaptation for Chronicles of Pripyat 4.26 IX-Ray by Hardcoon. HD Barkeep model and materials by Nestandart_5443, HD Pack SoC. Ashot's model is based on H8 Classic Pack COP 1.1 by hater8. Original game materials, including models, animations, voices and radio recordings, are from S.T.A.L.K.E.R. Shadow of Chernobyl and Clear Sky, GSC Game World and the respective rights holders.

Для настольных игр адаптированы три цикла из штатных игровых библиотек: `jup_b15_zulus_sit_idle`, `item_4_aim_0`, `item_2_attack_0`.

<details>
<summary>Файлы локализации — 2026.12.27-dev.153</summary>

Добавлены и обновлены тексты бара, настольных игр и заданий сталкеров.

- A `ixr_addons/zzzzzzzzzzzzzzz_pf-f1-item-spawner/configs/text/eng/st_pf_f1_raketa.xml`
- A `ixr_addons/zzzzzzzzzzzzzzz_pf-f1-item-spawner/configs/text/rus/st_pf_f1_raketa.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_raketa.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_rkt.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_skad.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_table.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_raketa.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_rkt.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_skad.xml`
- A `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_table.xml`
- A `ixr_addons/~rkt-fit/configs/text/eng/st_pf_rkt_poster.xml`
- A `ixr_addons/~rkt-fit/configs/text/eng/st_pf_rkt_posts.xml`
- A `ixr_addons/~rkt-fit/configs/text/eng/st_pf_rkt_services.xml`
- A `ixr_addons/~rkt-fit/configs/text/eng/st_pf_rkt_stages.xml`
- A `ixr_addons/~rkt-fit/configs/text/rus/st_pf_rkt_poster.xml`
- A `ixr_addons/~rkt-fit/configs/text/rus/st_pf_rkt_posts.xml`
- A `ixr_addons/~rkt-fit/configs/text/rus/st_pf_rkt_services.xml`
- A `ixr_addons/~rkt-fit/configs/text/rus/st_pf_rkt_stages.xml`
- M `ixr_addons/~minios-orders/configs/text/chs/st_minios_rumors.xml`
- M `ixr_addons/~minios-orders/configs/text/eng/st_minios_rumors.xml`
- M `ixr_addons/~minios-orders/configs/text/fra/st_minios_rumors.xml`
- M `ixr_addons/~minios-orders/configs/text/rus/st_minios_rumors.xml`
- M `ixr_addons/~pf-chs/configs/text/chs/st_pf_paq.xml`
- M `ixr_addons/~pf-pa-quests/configs/text/eng/st_pf_paq.xml`
- M `ixr_addons/~pf-pa-quests/configs/text/rus/st_pf_paq.xml`
- M `ixr_addons/~pf-pseudo-alife/configs/text/eng/st_pf_irc_npcs.xml`
- M `ixr_addons/~pf-pseudo-alife/configs/text/eng/st_pf_pa_rumors.xml`
- M `ixr_addons/~pf-pseudo-alife/configs/text/rus/st_pf_irc_npcs.xml`

</details>
