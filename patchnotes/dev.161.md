## 2026.12.30-dev.161

### Добавлено

- В разделе «Настройки → Игра» появился ползунок «Частота выбросов». Можно оставить обычное расписание или задать интервал от 24 до 168 игровых часов с шагом в час. В обычном режиме первый выброс назначается через 4–6 игровых часов, следующие — через 12–24 часа. Фиксированный интервал действует с первого выброса.

### Изменено

- Условия поручений IRC-NPC, включая гостей «Ракеты», теперь зависят от последнего известного ранга игрока на момент принятия, даже если он не в сети. Если статистики нет, используется ранг при появлении NPC. Уже принятые поручения не меняются.

Новая игра не нужна. После обновления полностью перезапустите игру.

<details>
<summary>Файлы локализации — 2026.12.30-dev.161</summary>

Частота выбросов. Добавлено 9 файлов, изменённых и удалённых файлов нет.

- A `gamedata/configs/text/chs/st_pf_emission_interval.xml`
- A `gamedata/configs/text/cze/st_pf_emission_interval.xml`
- A `gamedata/configs/text/eng/st_pf_emission_interval.xml`
- A `gamedata/configs/text/fra/st_pf_emission_interval.xml`
- A `gamedata/configs/text/ger/st_pf_emission_interval.xml`
- A `gamedata/configs/text/ita/st_pf_emission_interval.xml`
- A `gamedata/configs/text/pol/st_pf_emission_interval.xml`
- A `gamedata/configs/text/rus/st_pf_emission_interval.xml`
- A `gamedata/configs/text/spa/st_pf_emission_interval.xml`

</details>
