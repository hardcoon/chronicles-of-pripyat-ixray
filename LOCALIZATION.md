# Localization guide

Chronicles of Pripyat ships Russian (`rus`), English (`eng`), French (`fra`), and Simplified Chinese (`chs`). French is bundled as a separate IX-Ray addon at `ixr_addons/~pf-french`. New languages can use the same addon layout. Use a current build for the latest string IDs. UTF-8 localization support shipped with `2026.11.22-dev.116`. [Dev release notes](https://github.com/hardcoon/chronicles-of-pripyat-ixray/releases/tag/dev-2026.08.26.1)

## Localization changes

This log starts after the [dev.126 translation inventory](#translation-files-in-20261126-dev126). Each game version has its own collapsible entry, even if no localization files changed. The entry lists added, changed, and removed localization files by locale and installed path, including files installed by the launcher but not tracked in Git. Newer versions go first. A new translation may reuse an existing string ID from another language; it is not necessarily a new game string. Git-only source changes stay under Unreleased until they ship.

Starting with `2026.11.29-dev.132`, the consolidated base tables live under `ixr_addons/zz_main/configs/text/`. Yanov radio has its own `zz_radio_yanov` addon. Use those paths for current patches; the older paths in the release history describe the builds that shipped them. French, Simplified Chinese, and the active IRC addon remain separate.

<details>
<summary>2026.12.13-dev.147</summary>

No localization files changed.

</details>

<details>
<summary>2026.12.13-dev.146</summary>

No localization files changed.

</details>

<details>
<summary>2026.12.13-dev.145</summary>

- Added: ixr_addons/~HideoutFurniture/configs/text/chs/st_pf_hf_speaker.xml
- Added: ixr_addons/~HideoutFurniture/configs/text/cze/st_pf_hf_speaker.xml
- Modified: ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_online_tv.xml
- Added: ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_speaker.xml
- Added: ixr_addons/~HideoutFurniture/configs/text/fra/st_pf_hf_speaker.xml
- Added: ixr_addons/~HideoutFurniture/configs/text/ger/st_pf_hf_speaker.xml
- Added: ixr_addons/~HideoutFurniture/configs/text/ita/st_pf_hf_speaker.xml
- Added: ixr_addons/~HideoutFurniture/configs/text/pol/st_pf_hf_speaker.xml
- Modified: ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_online_tv.xml
- Added: ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_speaker.xml
- Added: ixr_addons/~HideoutFurniture/configs/text/spa/st_pf_hf_speaker.xml

</details>

<details>
<summary>2026.12.12-dev.144</summary>

No localization files changed. MiniOS reuses its existing localized hints.

</details>

<details>
<summary>2026.12.11-dev.143</summary>

No localization files changed. The MiniOS Start menu keeps the existing Russian and English labels.

</details>

<details>
<summary>2026.12.11-dev.142</summary>

Updated the MiniOS window status and control hints in English and Russian.

- Changed (English): `ixr_addons/~pf-minios/configs/text/eng/st_pf_minios.xml`.
- Changed (Russian): `ixr_addons/~pf-minios/configs/text/rus/st_pf_minios.xml`.

</details>

<details>
<summary>2026.12.11-dev.141</summary>

Updated the names and descriptions of the SSS grass controls in English and Russian.

- Changed (English): `ixr_addons/~sss/configs/text/eng/st_pf_sss.xml`.
- Changed (Russian): `ixr_addons/~sss/configs/text/rus/st_pf_sss.xml`.

</details>

<details>
<summary>2026.12.11-dev.140</summary>

Added MiniOS and Node-4 strings and the Night Attacks quest. Updated furniture item texts in all four languages and fixed the Simplified Chinese placement hints.

- Changed (English): `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_expansion_items.xml`.
- Changed (English): `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_stock.xml`.
- Changed (Russian): `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_expansion_items.xml`.
- Changed (Russian): `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_stock.xml`.
- Added (Simplified Chinese): `ixr_addons/~minios-orders/configs/text/chs/st_minios_rumors.xml`.
- Added (Simplified Chinese): `ixr_addons/~minios-orders/configs/text/chs/st_minios_shop.xml`.
- Added (Simplified Chinese): `ixr_addons/~minios-orders/configs/text/chs/st_pf_container_ambush.xml`.
- Added (English): `ixr_addons/~minios-orders/configs/text/eng/st_minios_rumors.xml`.
- Added (English): `ixr_addons/~minios-orders/configs/text/eng/st_minios_shop.xml`.
- Added (English): `ixr_addons/~minios-orders/configs/text/eng/st_pf_container_ambush.xml`.
- Added (French): `ixr_addons/~minios-orders/configs/text/fra/st_minios_rumors.xml`.
- Added (French): `ixr_addons/~minios-orders/configs/text/fra/st_minios_shop.xml`.
- Added (French): `ixr_addons/~minios-orders/configs/text/fra/st_pf_container_ambush.xml`.
- Added (Russian): `ixr_addons/~minios-orders/configs/text/rus/st_minios_rumors.xml`.
- Added (Russian): `ixr_addons/~minios-orders/configs/text/rus/st_minios_shop.xml`.
- Added (Russian): `ixr_addons/~minios-orders/configs/text/rus/st_pf_container_ambush.xml`.
- Changed (Simplified Chinese): `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_expansion_items.xml`.
- Changed (Simplified Chinese): `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_stock.xml`.
- Changed (Simplified Chinese): `ixr_addons/~pf-chs/configs/text/chs/st_pf_runtime_editor.xml`.
- Changed (French): `ixr_addons/~pf-french/configs/text/fra/st_pf_hf_expansion_items.xml`.
- Changed (French): `ixr_addons/~pf-french/configs/text/fra/st_pf_hf_stock.xml`.
- Added (English): `ixr_addons/~pf-minios/configs/text/eng/st_pf_minios.xml`.
- Added (English): `ixr_addons/~pf-minios/configs/text/eng/st_pf_minios_controls.xml`.
- Added (Russian): `ixr_addons/~pf-minios/configs/text/rus/st_pf_minios.xml`.
- Added (Russian): `ixr_addons/~pf-minios/configs/text/rus/st_pf_minios_controls.xml`.

</details>

<details>
<summary>2026.12.06-dev.139</summary>

No localization files changed.

</details>

<details>
<summary>2026.12.05-dev.138</summary>

Added the furniture radial menu in Russian, English, French, and Simplified Chinese. Updated the furniture guide in the PDA encyclopedia in all four languages.

- Added (Russian): `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_radial.xml`.
- Added (English): `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_radial.xml`.
- Added (French): `ixr_addons/~HideoutFurniture/configs/text/fra/st_pf_hf_radial.xml`.
- Added (Simplified Chinese): `ixr_addons/~HideoutFurniture/configs/text/chs/st_pf_hf_radial.xml`.
- Changed (Russian): `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_encyclopedia.xml`.
- Changed (Russian): `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_furniture.xml`.
- Changed (Russian): `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_interaction.xml`.
- Changed (Russian): `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_runtime_editor.xml`.
- Changed (English): `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_encyclopedia.xml`.
- Changed (English): `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_furniture.xml`.
- Changed (English): `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_interaction.xml`.
- Changed (English): `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_runtime_editor.xml`.
- Changed (French): `ixr_addons/~pf-french/configs/text/fra/st_pf_hf_encyclopedia.xml`.
- Changed (Simplified Chinese): `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_encyclopedia.xml`.

</details>

<details>
<summary>2026.12.04-dev.137</summary>

Updated the R4 distance setting in all four languages and the settings-save messages in Russian and English.

- Changed (Russian): `gamedata/configs/text/rus/zzz_pf_experimental_far_view.xml`.
- Changed (English): `gamedata/configs/text/eng/zzz_pf_experimental_far_view.xml`.
- Changed (French): `ixr_addons/~pf-french/configs/text/fra/zzz_pf_experimental_far_view.xml`.
- Changed (Simplified Chinese): `ixr_addons/~pf-chs/configs/text/chs/zzz_pf_experimental_far_view.xml`.
- Changed (Russian): `gamedata/configs/text/rus/st_pf_mod_options.xml`.
- Changed (English): `gamedata/configs/text/eng/st_pf_mod_options.xml`.

</details>

<details>
<summary>2026.12.04-dev.136</summary>

Added IRC settings strings and two Pripyat history entries in all four languages. Updated the Simplified Chinese IRC translation controls.

- Added (Russian): `ixr_addons/~irc-chat/configs/text/rus/st_pf_irc_settings.xml`.
- Added (English): `ixr_addons/~irc-chat/configs/text/eng/st_pf_irc_settings.xml`.
- Added (French): `ixr_addons/~pf-french/configs/text/fra/st_pf_irc_settings.xml`.
- Added (Simplified Chinese): `ixr_addons/~pf-chs/configs/text/chs/st_pf_irc_settings.xml`.
- Changed (Russian): `ixr_addons/zz_main/configs/text/rus/st_pf_history.xml`.
- Changed (English): `ixr_addons/zz_main/configs/text/eng/st_pf_history.xml`.
- Changed (French): `ixr_addons/~pf-french/configs/text/fra/st_pf_history.xml`.
- Changed (Simplified Chinese): `ixr_addons/~pf-chs/configs/text/chs/st_pf_history.xml`.
- Changed (Simplified Chinese): `ixr_addons/~pf-chs/configs/text/chs/st_pf_irc_translate.xml`.

</details>

<details>
<summary>2026.12.03-dev.135</summary>

Updated the NPC and scene editor's placement hints in all four languages.

- Changed (English): `ixr_addons/~npc-scene/configs/text/eng/st_pf_ns.xml`.
- Changed (Russian): `ixr_addons/~npc-scene/configs/text/rus/st_pf_ns.xml`.
- Changed (French): `ixr_addons/~pf-french/configs/text/fra/st_pf_ns.xml`.
- Changed (Simplified Chinese): `ixr_addons/~pf-chs/configs/text/chs/st_pf_ns.xml`.

</details>

<details>
<summary>2026.12.02-dev.134</summary>

This update adds strings for the flat TV screen, the developer-only faction relations editor, the vehicle radio key hint, the indoor pseudo HDR toggle, and the 3D scopes toggle.

- Added (English): `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_tv_screen.xml` — flat TV screen and its sizes.
- Added (Russian): `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_tv_screen.xml` — flat TV screen and its sizes.
- Added (English): `ixr_addons/~pf-relations/configs/text/eng/st_pf_relations.xml` — faction relations editor.
- Added (Russian): `ixr_addons/~pf-relations/configs/text/rus/st_pf_relations.xml` — faction relations editor.
- Changed (English): `gamedata/configs/text/eng/st_pf_mod_options.xml` — indoor pseudo HDR toggle.
- Changed (Russian): `gamedata/configs/text/rus/st_pf_mod_options.xml` — indoor pseudo HDR toggle.
- Changed (French): `ixr_addons/~pf-french/configs/text/fra/st_pf_mod_options.xml` — indoor pseudo HDR toggle.
- Changed (Simplified Chinese): `ixr_addons/~pf-chs/configs/text/chs/st_pf_mod_options.xml` — indoor pseudo HDR toggle.
- Changed (English): `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_interaction.xml` — vehicle radio key hint.
- Changed (Russian): `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_interaction.xml` — vehicle radio key hint.
- Changed (English): `ixr_addons/zz_main/configs/text/eng/zz_pf_field_archive.xml` — 3D scopes toggle.
- Changed (Russian): `ixr_addons/zz_main/configs/text/rus/zz_pf_field_archive.xml` — 3D scopes toggle.
- Changed (French): `ixr_addons/~pf-french/configs/text/fra/ui_st_mm.xml` — 3D scopes toggle.
- Changed (Simplified Chinese): `ixr_addons/~pf-chs/configs/text/chs/ui_st_mm.xml` — 3D scopes toggle.

</details>

<details>
<summary>2026.11.30-dev.133</summary>

The Historical Reference adds 51 articles, an article discovery notification, and the Historian achievement with its PDA notification. The options and furniture tables add labels for 3D PDA brightness and the small rug.

- Added (English): `ixr_addons/zz_main/configs/text/eng/st_pf_history.xml` — 107 strings.
- Added (Russian): `ixr_addons/zz_main/configs/text/rus/st_pf_history.xml` — 107 strings.
- Added (French): `ixr_addons/~pf-french/configs/text/fra/st_pf_history.xml` — 107 strings.
- Added (Simplified Chinese): `ixr_addons/~pf-chs/configs/text/chs/st_pf_history.xml` — 107 strings.
- Changed (English): `gamedata/configs/text/eng/st_pf_mod_options.xml` — 3D PDA brightness.
- Changed (Russian): `gamedata/configs/text/rus/st_pf_mod_options.xml` — 3D PDA brightness.
- Changed (English): `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_even_more_items.xml` — small rug.
- Changed (Russian): `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_even_more_items.xml` — small rug.

Achievement keys: `pf_history_historian_name`, `pf_history_historian_descr`, and `pf_history_achievement_received`. Keep the notification's `%s` placeholder for the localized achievement name.

</details>

<details>
<summary>2026.11.29-dev.132</summary>

The stock tables moved without changes to their text or string IDs. The retired IRC copy was removed; the active IRC addon is unchanged. Hideout Furniture added the two wooden-table size labels in English and Russian.

- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_items_mutant_parts_lz_nm.xml` → `ixr_addons/zz_main/configs/text/eng/st_items_mutant_parts_lz_nm.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_itm_minimod_lz_nm.xml` → `ixr_addons/zz_main/configs/text/eng/st_itm_minimod_lz_nm.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_lz_detector_batteries.xml` → `ixr_addons/zz_main/configs/text/eng/st_lz_detector_batteries.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_lz_dynamic_surge_cover.xml` → `ixr_addons/zz_main/configs/text/eng/st_lz_dynamic_surge_cover.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_lz_iwp_flyaga.xml` → `ixr_addons/zz_main/configs/text/eng/st_lz_iwp_flyaga.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_lz_iwp_gasmasks.xml` → `ixr_addons/zz_main/configs/text/eng/st_lz_iwp_gasmasks.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_lz_new_mechanics.xml` → `ixr_addons/zz_main/configs/text/eng/st_lz_new_mechanics.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_pf_beacon_locator.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_beacon_locator.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_pf_beacon_safe_travel.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_beacon_safe_travel.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/rus/mod_st_lz_iwp_flyaga_zzzz_pf_item_use_encoding.xml` → `ixr_addons/zz_main/configs/text/rus/mod_st_lz_iwp_flyaga_zzzz_pf_item_use_encoding.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/rus/mod_st_lz_new_mechanics_zzzz_pf_item_use_encoding.xml` → `ixr_addons/zz_main/configs/text/rus/mod_st_lz_new_mechanics_zzzz_pf_item_use_encoding.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_items_mutant_parts_lz_nm.xml` → `ixr_addons/zz_main/configs/text/rus/st_items_mutant_parts_lz_nm.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_itm_minimod_lz_nm.xml` → `ixr_addons/zz_main/configs/text/rus/st_itm_minimod_lz_nm.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_lz_detector_batteries.xml` → `ixr_addons/zz_main/configs/text/rus/st_lz_detector_batteries.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_lz_dynamic_surge_cover.xml` → `ixr_addons/zz_main/configs/text/rus/st_lz_dynamic_surge_cover.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_lz_iwp_flyaga.xml` → `ixr_addons/zz_main/configs/text/rus/st_lz_iwp_flyaga.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_lz_iwp_gasmasks.xml` → `ixr_addons/zz_main/configs/text/rus/st_lz_iwp_gasmasks.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_lz_new_mechanics.xml` → `ixr_addons/zz_main/configs/text/rus/st_lz_new_mechanics.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_pf_beacon_locator.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_beacon_locator.xml`
- Moved: `ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_pf_beacon_safe_travel.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_beacon_safe_travel.xml`
- Moved: `ixr_addons/zzz_lz-pda-hacking/configs/text/eng/st_lz_pda_hacking.xml` → `ixr_addons/zz_main/configs/text/eng/st_lz_pda_hacking.xml`
- Moved: `ixr_addons/zzz_lz-pda-hacking/configs/text/eng/st_pf_pda_hacking_boot_ui.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_pda_hacking_boot_ui.xml`
- Moved: `ixr_addons/zzz_lz-pda-hacking/configs/text/rus/st_lz_pda_hacking.xml` → `ixr_addons/zz_main/configs/text/rus/st_lz_pda_hacking.xml`
- Moved: `ixr_addons/zzz_lz-pda-hacking/configs/text/rus/st_pf_pda_hacking_boot_ui.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_pda_hacking_boot_ui.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_cop_armor_indicators.xml` → `ixr_addons/zz_main/configs/text/eng/st_cop_armor_indicators.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_nlc_art_cooking.xml` → `ixr_addons/zz_main/configs/text/eng/st_lz_nlc_art_cooking.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_nlc_artifact_ui_labels.xml` → `ixr_addons/zz_main/configs/text/eng/st_lz_nlc_artifact_ui_labels.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_nlc_natural_artifacts.xml` → `ixr_addons/zz_main/configs/text/eng/st_lz_nlc_natural_artifacts.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_orders_field_supplies.xml` → `ixr_addons/zz_main/configs/text/eng/st_lz_orders_field_supplies.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_orders_natural_artifacts.xml` → `ixr_addons/zz_main/configs/text/eng/st_lz_orders_natural_artifacts.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_pripyat_city_notes.xml` → `ixr_addons/zz_main/configs/text/eng/st_lz_pripyat_city_notes.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_anomalous_upgrades.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_anomalous_upgrades.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_beacon_dialogs.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_beacon_dialogs.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_binocular.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_binocular.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_metal_part_repair_balance.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_metal_part_repair_balance.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_monolith_hello.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_monolith_hello.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_novikov_upgrade_access.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_novikov_upgrade_access.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_sleepbag_balance.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_sleepbag_balance.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_stash_encyclopedia.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_stash_encyclopedia.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_yanov_nitro_services.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_yanov_nitro_services.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/mod_zz_pripyat_full_overrides_pf_metal_detector_range.xml` → `ixr_addons/zz_main/configs/text/rus/mod_zz_pripyat_full_overrides_pf_metal_detector_range.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_cop_armor_indicators.xml` → `ixr_addons/zz_main/configs/text/rus/st_cop_armor_indicators.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_nlc_art_cooking.xml` → `ixr_addons/zz_main/configs/text/rus/st_lz_nlc_art_cooking.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_nlc_artifact_ui_labels.xml` → `ixr_addons/zz_main/configs/text/rus/st_lz_nlc_artifact_ui_labels.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_nlc_natural_artifacts.xml` → `ixr_addons/zz_main/configs/text/rus/st_lz_nlc_natural_artifacts.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_orders_field_supplies.xml` → `ixr_addons/zz_main/configs/text/rus/st_lz_orders_field_supplies.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_orders_natural_artifacts.xml` → `ixr_addons/zz_main/configs/text/rus/st_lz_orders_natural_artifacts.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_pripyat_city_notes.xml` → `ixr_addons/zz_main/configs/text/rus/st_lz_pripyat_city_notes.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_anomalous_upgrades.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_anomalous_upgrades.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_beacon_dialogs.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_beacon_dialogs.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_binocular.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_binocular.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_metal_part_repair_balance.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_metal_part_repair_balance.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_monolith_hello.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_monolith_hello.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_novikov_upgrade_access.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_novikov_upgrade_access.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_sleepbag_balance.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_sleepbag_balance.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_stash_encyclopedia.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_stash_encyclopedia.xml`
- Moved: `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_yanov_nitro_services.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_yanov_nitro_services.xml`
- Moved: `ixr_addons/zzzzzzzzzz_pf-inventory-ui-la-visual-dev/configs/text/eng/st_pf_inventory_ui_dialogs.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_inventory_ui_dialogs.xml`
- Moved: `ixr_addons/zzzzzzzzzz_pf-inventory-ui-la-visual-dev/configs/text/rus/st_pf_inventory_ui_dialogs.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_inventory_ui_dialogs.xml`
- Moved: `ixr_addons/zzzzzzzzzz_pf-lore-coordinate-note/configs/text/eng/st_pf_lore_coordinates.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_lore_coordinates.xml`
- Moved: `ixr_addons/zzzzzzzzzz_pf-lore-coordinate-note/configs/text/rus/st_pf_lore_coordinates.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_lore_coordinates.xml`
- Moved: `ixr_addons/zzzzzzzzzz_pf-procedural-anomalies-test/configs/text/eng/st_pf_novikov_anomaly_dialog.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_novikov_anomaly_dialog.xml`
- Moved: `ixr_addons/zzzzzzzzzz_pf-procedural-anomalies-test/configs/text/eng/st_pf_proc_group_markers.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_proc_group_markers.xml`
- Moved: `ixr_addons/zzzzzzzzzz_pf-procedural-anomalies-test/configs/text/rus/st_pf_novikov_anomaly_dialog.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_novikov_anomaly_dialog.xml`
- Moved: `ixr_addons/zzzzzzzzzz_pf-procedural-anomalies-test/configs/text/rus/st_pf_proc_group_markers.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_proc_group_markers.xml`
- Moved: `ixr_addons/zzzzzzzzzzz_pf-jump-isolator/configs/text/eng/st_pf_jump_isolator.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_jump_isolator.xml`
- Moved: `ixr_addons/zzzzzzzzzzz_pf-jump-isolator/configs/text/rus/st_pf_jump_isolator.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_jump_isolator.xml`
- Moved: `ixr_addons/zzzzzzzzzzzz_pf-unique-keys/configs/text/eng/st_pf_unique_keys.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_unique_keys.xml`
- Moved: `ixr_addons/zzzzzzzzzzzz_pf-unique-keys/configs/text/rus/st_pf_unique_keys.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_unique_keys.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/chs/zz_pf_field_archive.xml` → `ixr_addons/zz_main/configs/text/chs/zz_pf_field_archive.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/cze/zz_pf_field_archive.xml` → `ixr_addons/zz_main/configs/text/cze/zz_pf_field_archive.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/eng/mod_ui_st_ixray_zzzz_pf_console_cleanup_utf8.xml` → `ixr_addons/zz_main/configs/text/eng/mod_ui_st_ixray_zzzz_pf_console_cleanup_utf8.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/eng/mod_ui_st_mm_zzzz_pf_console_cleanup_utf8.xml` → `ixr_addons/zz_main/configs/text/eng/mod_ui_st_mm_zzzz_pf_console_cleanup_utf8.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/eng/zz_pf_field_archive.xml` → `ixr_addons/zz_main/configs/text/eng/zz_pf_field_archive.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/fra/zz_pf_field_archive.xml` → `ixr_addons/zz_main/configs/text/fra/zz_pf_field_archive.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/ger/zz_pf_field_archive.xml` → `ixr_addons/zz_main/configs/text/ger/zz_pf_field_archive.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/ita/zz_pf_field_archive.xml` → `ixr_addons/zz_main/configs/text/ita/zz_pf_field_archive.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/pol/zz_pf_field_archive.xml` → `ixr_addons/zz_main/configs/text/pol/zz_pf_field_archive.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/rus/mod_ui_st_ixray_zzzz_pf_console_cleanup_utf8.xml` → `ixr_addons/zz_main/configs/text/rus/mod_ui_st_ixray_zzzz_pf_console_cleanup_utf8.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/rus/mod_ui_st_mm_zzzz_pf_console_cleanup_utf8.xml` → `ixr_addons/zz_main/configs/text/rus/mod_ui_st_mm_zzzz_pf_console_cleanup_utf8.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/rus/mod_ui_st_screen_zzzz_pf_console_cleanup_utf8.xml` → `ixr_addons/zz_main/configs/text/rus/mod_ui_st_screen_zzzz_pf_console_cleanup_utf8.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/rus/zz_pf_field_archive.xml` → `ixr_addons/zz_main/configs/text/rus/zz_pf_field_archive.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/spa/zz_pf_field_archive.xml` → `ixr_addons/zz_main/configs/text/spa/zz_pf_field_archive.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzz_pf-yanov-radio/configs/text/eng/st_pf_yanov_radio.xml` → `ixr_addons/zz_radio_yanov/configs/text/eng/st_pf_yanov_radio.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzz_pf-yanov-radio/configs/text/rus/st_pf_yanov_radio.xml` → `ixr_addons/zz_radio_yanov/configs/text/rus/st_pf_yanov_radio.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzz_pf-weapon-attachment-compat/configs/text/eng/mod_st_items_weapons_pf_attachment_compat.xml` → `ixr_addons/zz_main/configs/text/eng/mod_st_items_weapons_pf_attachment_compat.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzz_pf-weapon-attachment-compat/configs/text/rus/mod_st_items_weapons_pf_attachment_compat.xml` → `ixr_addons/zz_main/configs/text/rus/mod_st_items_weapons_pf_attachment_compat.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/eng/st_pf_nes.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_nes.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/eng/st_pf_puzzles.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_puzzles.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/eng/st_pf_puzzles_net.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_puzzles_net.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/eng/st_pf_puzzles_solo.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_puzzles_solo.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/eng/st_pf_puzzles_unequal.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_puzzles_unequal.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/eng/st_pf_puzzles_wordle.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_puzzles_wordle.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/rus/st_pf_nes.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_nes.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/rus/st_pf_puzzles.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_puzzles.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/rus/st_pf_puzzles_net.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_puzzles_net.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/rus/st_pf_puzzles_solo.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_puzzles_solo.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/rus/st_pf_puzzles_unequal.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_puzzles_unequal.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/rus/st_pf_puzzles_wordle.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_puzzles_wordle.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-user-map-filter/configs/text/eng/st_pf_user_map_filter.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_user_map_filter.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-user-map-filter/configs/text/rus/st_pf_user_map_filter.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_user_map_filter.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzz_pf-user-gps-coordinates/configs/text/eng/st_pf_user_gps.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_user_gps.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzz_pf-user-gps-coordinates/configs/text/rus/st_pf_user_gps.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_user_gps.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-quest-statistics-fixes/configs/text/eng/st_pf_quest_statistics_fixes.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_quest_statistics_fixes.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-quest-statistics-fixes/configs/text/rus/st_pf_quest_statistics_fixes.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_quest_statistics_fixes.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomaly-scanner/configs/text/eng/st_pf_anomaly_scanner.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_anomaly_scanner.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomaly-scanner/configs/text/eng/st_pf_guardian_city_notes.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_guardian_city_notes.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomaly-scanner/configs/text/rus/st_pf_anomaly_scanner.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_anomaly_scanner.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomaly-scanner/configs/text/rus/st_pf_guardian_city_notes.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_guardian_city_notes.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomalous-boots/configs/text/eng/mod_st_lz_new_mechanics_pf_anomalous_boots.xml` → `ixr_addons/zz_main/configs/text/eng/mod_st_lz_new_mechanics_pf_anomalous_boots.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomalous-boots/configs/text/eng/st_pf_anomalous_boots.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_anomalous_boots.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomalous-boots/configs/text/rus/mod_st_lz_new_mechanics_pf_anomalous_boots.xml` → `ixr_addons/zz_main/configs/text/rus/mod_st_lz_new_mechanics_pf_anomalous_boots.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomalous-boots/configs/text/rus/st_pf_anomalous_boots.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_anomalous_boots.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-accessibility-captions/configs/text/eng/st_pf_accessibility_captions.xml` → `ixr_addons/zz_main/configs/text/eng/st_pf_accessibility_captions.xml`
- Moved: `ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-accessibility-captions/configs/text/rus/st_pf_accessibility_captions.xml` → `ixr_addons/zz_main/configs/text/rus/st_pf_accessibility_captions.xml`
- Removed from the game packages: `ixr_addons/zzzzzzzzzzzzzzzz_pf-irc-chat/configs/text/eng/st_pf_irc_chat.xml`
- Removed from the game packages: `ixr_addons/zzzzzzzzzzzzzzzz_pf-irc-chat/configs/text/rus/st_pf_irc_chat.xml`
- Changed: `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_expansion_items.xml` — added `pf_hfe_table_2_size_big` and `pf_hfe_table_2_size_small`.
- Changed: `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_expansion_items.xml` — added `pf_hfe_table_2_size_big` and `pf_hfe_table_2_size_small`.

</details>

<details>
<summary>2026.11.29-dev.131</summary>

### Simplified Chinese (chs)

**`ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/chs/zz_pf_field_archive.xml`**

- Added Chinese translations for menu actions: `pf_fa_back`, `pf_fa_continue`, `pf_fa_disconnect`, `pf_fa_load_game`, `pf_fa_logout`, `pf_fa_new_game`, `pf_fa_quit`, `pf_fa_quit_plain`, `pf_fa_quit_to_menu`, `pf_fa_return_game`, `pf_fa_save_game`, and `pf_fa_settings`.
- Added Chinese translations for menu modes: `pf_fa_developer`, `pf_fa_experienced`, `pf_fa_internet`, `pf_fa_localnet`, and `pf_fa_stalker`.
- Added `pf_fa_localization_credit_chs` to thank ALittleHuman in the menu.
- Added seven dialog labels: `pf_fa_back_plain`, `pf_fa_delete`, `pf_fa_load`, `pf_fa_load_title`, `pf_fa_save`, `pf_fa_save_title`, `pf_fa_settings_title`.
- Added 92 settings labels:
  - `pf_fa_opt_mm_mp_cancel`, `pf_fa_opt_pf_ui_enable_developer_mode`, `pf_fa_opt_renderer_r4`, `pf_fa_opt_ui_mm_aberration`, `pf_fa_opt_ui_mm_action`
  - `pf_fa_opt_ui_mm_advanced`, `pf_fa_opt_ui_mm_alternative`, `pf_fa_opt_ui_mm_anisotropic`, `pf_fa_opt_ui_mm_apply`, `pf_fa_opt_ui_mm_bobbing_factor`
  - `pf_fa_opt_ui_mm_brightness`, `pf_fa_opt_ui_mm_cancel`, `pf_fa_opt_ui_mm_cas_sharpening`, `pf_fa_opt_ui_mm_contrast`, `pf_fa_opt_ui_mm_controls`
  - `pf_fa_opt_ui_mm_crosshair_distance`, `pf_fa_opt_ui_mm_crouch_toggle`, `pf_fa_opt_ui_mm_default`, `pf_fa_opt_ui_mm_detail_density`, `pf_fa_opt_ui_mm_dof`
  - `pf_fa_opt_ui_mm_dof_reload`, `pf_fa_opt_ui_mm_dof_talk`, `pf_fa_opt_ui_mm_dyn_crosshair`, `pf_fa_opt_ui_mm_dynamic_music`, `pf_fa_opt_ui_mm_eax`
  - `pf_fa_opt_ui_mm_far_view_profile`, `pf_fa_opt_ui_mm_fullscreen`, `pf_fa_opt_ui_mm_gameplay`, `pf_fa_opt_ui_mm_gamma`, `pf_fa_opt_ui_mm_geometry_lod`
  - `pf_fa_opt_ui_mm_grass_distance`, `pf_fa_opt_ui_mm_hashed_alpha_test`, `pf_fa_opt_ui_mm_hit_slowmo`, `pf_fa_opt_ui_mm_important_save`, `pf_fa_opt_ui_mm_invert_mouse`
  - `pf_fa_opt_ui_mm_key`, `pf_fa_opt_ui_mm_keyboard_setup`, `pf_fa_opt_ui_mm_lang`, `pf_fa_opt_ui_mm_light_distance`, `pf_fa_opt_ui_mm_lights_details`
  - `pf_fa_opt_ui_mm_master_volume`, `pf_fa_opt_ui_mm_mouse_sense`, `pf_fa_opt_ui_mm_mouse_sense_ui`, `pf_fa_opt_ui_mm_mt_tex_load`, `pf_fa_opt_ui_mm_music_pack`
  - `pf_fa_opt_ui_mm_music_volume`, `pf_fa_opt_ui_mm_npc_torch`, `pf_fa_opt_ui_mm_puddles`, `pf_fa_opt_ui_mm_quality_presets`, `pf_fa_opt_ui_mm_r1_detail_textures`
  - `pf_fa_opt_ui_mm_r2_cloud_shadows`, `pf_fa_opt_ui_mm_r2_detail_bump`, `pf_fa_opt_ui_mm_r2_details_shadows`, `pf_fa_opt_ui_mm_r2_steep_parallax`, `pf_fa_opt_ui_mm_r2_sun`
  - `pf_fa_opt_ui_mm_r2_sun_quality`, `pf_fa_opt_ui_mm_r3_dynamic_wet_surfaces`, `pf_fa_opt_ui_mm_r3_volumetric_smoke`, `pf_fa_opt_ui_mm_r4_enable_tessellation`, `pf_fa_opt_ui_mm_r4_hud_shadows`
  - `pf_fa_opt_ui_mm_r__smap_size`, `pf_fa_opt_ui_mm_r_actor_shadow`, `pf_fa_opt_ui_mm_r_scale_mode`, `pf_fa_opt_ui_mm_r_scale_preset`, `pf_fa_opt_ui_mm_renderer`
  - `pf_fa_opt_ui_mm_resolution`, `pf_fa_opt_ui_mm_saturation`, `pf_fa_opt_ui_mm_screenshot_format`, `pf_fa_opt_ui_mm_show_crosshair`, `pf_fa_opt_ui_mm_show_weapon`
  - `pf_fa_opt_ui_mm_simply`, `pf_fa_opt_ui_mm_snd_device`, `pf_fa_opt_ui_mm_soft_particles`, `pf_fa_opt_ui_mm_soft_water`, `pf_fa_opt_ui_mm_sound`
  - `pf_fa_opt_ui_mm_ssao_text`, `pf_fa_opt_ui_mm_sslr_water`, `pf_fa_opt_ui_mm_sun_quality`, `pf_fa_opt_ui_mm_sun_shafts`, `pf_fa_opt_ui_mm_supersample`
  - `pf_fa_opt_ui_mm_texture_quality`, `pf_fa_opt_ui_mm_tips`, `pf_fa_opt_ui_mm_vid_scale`, `pf_fa_opt_ui_mm_video`, `pf_fa_opt_ui_mm_vignette`
  - `pf_fa_opt_ui_mm_vis_distance`, `pf_fa_opt_ui_mm_volumetric_light`, `pf_fa_opt_ui_mm_vsync`, `pf_fa_opt_ui_mm_wpn_aim_toggle`, `pf_fa_opt_ui_rs_device_active`
  - `pf_fa_opt_ui_rs_fps_show`, `pf_fa_opt_ui_st_disable_hud`

The 117 custom menu entries and the Simplified Chinese addon are included in both the full game and the delta from dev.130. The client-side IRC change keeps Chinese text in UTF-8 in both PDA layouts; it does not change the network protocol. Strings without a Chinese translation fall back to English when the same ID exists.

### Localization files in this release

- Added: `ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/chs/zz_pf_field_archive.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_characters_zzzz_pf_console_cleanup_windows1251.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_dialogs_zaton_stcopwp.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_items_weapons_pf_attachment_compat.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_items_weapons_stcopwp_pf_attachment_compat.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_lz_iwp_flyaga_zzzz_pf_item_use_encoding.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_lz_new_mechanics_pf_anomalous_boots.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_lz_new_mechanics_pf_hf_repair.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_lz_new_mechanics_zzzz_pf_item_use_encoding.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_pf_door_qa_zzzz_pf_item_use_encoding.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_pf_npc_editor_zzzz_pf_item_use_encoding.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_pf_qa_point_logger_zzzz_pf_item_use_encoding.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_pf_scientist_bunker_zzzz_pf_item_use_encoding.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_pf_stash_qa_zzzz_pf_item_use_encoding.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_st_pripyat_full_iwp_zzzz_pf_console_cleanup_windows1251.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_ui_st_ixray_zzzz_pf_console_cleanup_utf8.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_ui_st_ixray_zzzz_pf_console_cleanup_windows1251.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_ui_st_keybinding_pf_vehicle_radio.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_ui_st_keybinding_zzzz_pf_console_cleanup_utf8.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_ui_st_loadscreen_zzzz_pf_console_cleanup_utf8.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_ui_st_mm_zzzz_pf_console_cleanup_utf8.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_ui_st_mm_zzzz_pf_console_cleanup_windows1251.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_ui_st_other_zzzz_pf_console_cleanup_windows1251.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_ui_st_pda_pf_pa_loners.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_ui_st_screen_zzzz_pf_console_cleanup_utf8.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/mod_ui_st_screen_zzzz_pf_console_cleanup_windows1251.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/pf_news_debug.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_achievement.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_characters.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_cop_armor_indicators.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_dcp_vehicle_ammo.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_dialog_manager.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_dialogs.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_dialogs_jupiter.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_dialogs_pripyat.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_dialogs_zaton.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_generate_fnames.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_generate_snames.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_items_artefacts.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_items_dead_air_letters.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_items_equipment.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_items_mutant_parts_lz_nm.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_items_outfit.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_items_quest.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_items_weapons.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_items_weapons_stcopwp.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_items_weapons_upgrades.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_itm_minimod_lz_nm.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_land_names.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_lz_detector_batteries.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_lz_dynamic_surge_cover.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_lz_iwp_flyaga.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_lz_iwp_gasmasks.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_lz_new_mechanics.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_lz_nlc_art_cooking.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_lz_nlc_artifact_ui_labels.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_lz_nlc_natural_artifacts.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_lz_orders_field_supplies.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_lz_orders_natural_artifacts.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_lz_pda_hacking.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_lz_pripyat_city_notes.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_mp_mapdesc.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_mp_speechmenu.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_mp_teamdesc.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_accessibility_captions.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_active_metal_detectors.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_anomalous_boots.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_anomalous_upgrades.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_anomaly_scanner.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_beacon_dialogs.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_beacon_locator.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_beacon_safe_travel.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_binocular.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_bodycam.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_buffer.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_camera.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_chs_name.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_city_horrors.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_copyright_music.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_developer_achievement.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_developer_mode.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_door_qa.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_dynamic_hud.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_dynamic_stashes.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_emission_lamps.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_f1_item_spawner.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_garland.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_guardian_city_notes.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hawaiian_stash_sales.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_appliances.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_building.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_bulb.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_campfire_cooking.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_campfires.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_cooked_meat.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_encyclopedia.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_even_more_items.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_expansion.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_expansion_items.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_furniture.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_furniture_items.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_interaction.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_map.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_map2.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_map3.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_native_doors.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_nf.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_online_tv.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_radio_controls.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_radio_playlists.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_raw_meat.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_stock.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_hf_workbench.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_interiors.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_inventory_ui_dialogs.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_irc_channel_controls.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_irc_chat.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_irc_multichannel.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_irc_network.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_irc_npcs.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_irc_profiles.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_irc_translate.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_jump_isolator.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_lore_coordinates.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_metal_detector.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_metal_part_repair_balance.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_minimap_settings.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_mod_options.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_monolith_hello.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_nes.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_nocturne.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_nocturne_route.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_novikov_anomaly_dialog.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_novikov_upgrade_access.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_npc_editor.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_ns.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_on_the_edge.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_pa_dialogs.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_pa_help.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_pa_options.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_pa_rumors.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_paq.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_past_memorial.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_pda3d.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_pda_achievements.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_pda_hacking_boot_ui.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_pda_player_stats.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_pda_vip.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_photo_cards.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_photographer.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_proc_group_markers.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_puzzles.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_puzzles_net.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_puzzles_solo.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_puzzles_unequal.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_puzzles_wordle.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_qa_point_logger.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_quest_statistics_fixes.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_runtime_editor.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_save_integrity.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_scientist_bunker.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_shift_transfer.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_sleep_timelapse.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_sleepbag_balance.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_smoke.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_sss.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_st_watch.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_stash_encyclopedia.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_stash_qa.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_stash_settings.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_story_continuation.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_story_documents.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_story_encounter.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_thirst.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_transparent_ui.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_travel.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_trees.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_unique_keys.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_user_gps.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_user_map_filter.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_user_map_markers.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_vehicle_hud.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_vehicle_service.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_vehicle_settings.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_video_settings.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_yanov.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_yanov_freedom_residents.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_yanov_nimble.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_yanov_nitro_services.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_yanov_radio.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pf_yanov_savka.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pripyat_full_iwp.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_pripyat_full_stashes.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_quests_general.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_quests_jupiter.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_quests_pripyat.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_quests_zaton.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/st_subtitles.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/ui_st_credits.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/ui_st_inventory.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/ui_st_ixray.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/ui_st_keybinding.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/ui_st_loadscreen.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/ui_st_mm.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/ui_st_mp.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/ui_st_other.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/ui_st_pda.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/ui_st_screen.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/zz_pripyat_full_overrides.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/zzz_pf_experimental_far_view.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/zzz_pf_stash_statistics.xml`
- Added: `ixr_addons/~pf-chs/configs/text/chs/zzzz_pf_vehicle_keybindings.xml`

</details>

<details>
<summary>2026.11.29-dev.130</summary>

Added 2 localization XML files and changed 7. There are 60 added and 35 updated locale-specific entries. No string IDs were removed.

For Yakov's claw and dummy order, the title now uses `lz_order_yakov_claw_dummy_title` instead of `lz_order_yakov_whisper_title`. The description and the notice board use `lz_order_yakov_claw_dummy_descr` instead of `lz_order_yakov_whisper_descr` and `lz_order_yakov_whisper_board_descr`. The earlier keys remain available for existing saves.

### English (eng)

**Changed:** `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_nlc_art_cooking.xml`

- Added: `lz_order_yakov_claw_dummy_descr`, `lz_order_yakov_claw_dummy_title`.
- Changed: `lz_order_yakov_chimera_trophy_descr`, `lz_order_yakov_chimera_trophy_title`, `lz_order_yakov_common_tissue_descr`, `lz_order_yakov_controller_sample_descr`, `lz_order_yakov_controller_sample_title`, `lz_order_yakov_field_anatomy_descr`, `lz_order_yakov_field_meat_descr`, `lz_order_yakov_giant_organs_descr`.
- Changed: `lz_order_yakov_hunter_trophies_descr`, `lz_order_yakov_predator_tissue_descr`, `lz_order_yakov_psi_organs_descr`.

**Changed:** `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_expansion_items.xml`

- Changed: `pf_hfe_table_2_desc`.

**Changed:** `ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_map3.xml`

- Added: `pf_hfg_tent_desc`, `pf_hfg_tent_name`.

**Added:** `ixr_addons/~pf-interiors/configs/text/eng/st_pf_editor_keys.xml`

- Added: `pf_editor_keys_advanced`, `pf_editor_keys_align`, `pf_editor_keys_cancel`, `pf_editor_keys_capture`, `pf_editor_keys_collision`, `pf_editor_keys_conflict`, `pf_editor_keys_copy`, `pf_editor_keys_defaults`.
- Added: `pf_editor_keys_display`, `pf_editor_keys_fine`, `pf_editor_keys_game`, `pf_editor_keys_height`, `pf_editor_keys_hint`, `pf_editor_keys_magnet`, `pf_editor_keys_move`, `pf_editor_keys_place`.
- Added: `pf_editor_keys_preview`, `pf_editor_keys_rotate`, `pf_editor_keys_rotation_axis`, `pf_editor_keys_save_error`, `pf_editor_keys_simple`, `pf_editor_keys_snap`, `pf_editor_keys_taken`, `pf_editor_keys_title`.
- Added: `pf_editor_keys_waiting`.

### Russian (rus)

**Changed:** `ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_nlc_art_cooking.xml`

- Added: `lz_order_yakov_claw_dummy_descr`, `lz_order_yakov_claw_dummy_title`.
- Changed: `lz_order_yakov_chimera_trophy_descr`, `lz_order_yakov_chimera_trophy_title`, `lz_order_yakov_common_tissue_descr`, `lz_order_yakov_controller_sample_descr`, `lz_order_yakov_controller_sample_title`, `lz_order_yakov_field_anatomy_descr`, `lz_order_yakov_field_meat_descr`, `lz_order_yakov_giant_organs_descr`.
- Changed: `lz_order_yakov_hunter_trophies_descr`, `lz_order_yakov_predator_tissue_descr`, `lz_order_yakov_psi_organs_descr`.

**Changed:** `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_expansion_items.xml`

- Changed: `pf_hfe_table_2_desc`.

**Changed:** `ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_map3.xml`

- Added: `pf_hfg_tent_desc`, `pf_hfg_tent_name`.

**Added:** `ixr_addons/~pf-interiors/configs/text/rus/st_pf_editor_keys.xml`

- Added: `pf_editor_keys_advanced`, `pf_editor_keys_align`, `pf_editor_keys_cancel`, `pf_editor_keys_capture`, `pf_editor_keys_collision`, `pf_editor_keys_conflict`, `pf_editor_keys_copy`, `pf_editor_keys_defaults`.
- Added: `pf_editor_keys_display`, `pf_editor_keys_fine`, `pf_editor_keys_game`, `pf_editor_keys_height`, `pf_editor_keys_hint`, `pf_editor_keys_magnet`, `pf_editor_keys_move`, `pf_editor_keys_place`.
- Added: `pf_editor_keys_preview`, `pf_editor_keys_rotate`, `pf_editor_keys_rotation_axis`, `pf_editor_keys_save_error`, `pf_editor_keys_simple`, `pf_editor_keys_snap`, `pf_editor_keys_taken`, `pf_editor_keys_title`.
- Added: `pf_editor_keys_waiting`.

### French (fra)

**Changed:** `ixr_addons/~pf-french/configs/text/fra/st_lz_nlc_art_cooking.xml`

- Added: `lz_order_yakov_claw_dummy_descr`, `lz_order_yakov_claw_dummy_title`.
- Changed: `lz_order_yakov_chimera_trophy_descr`, `lz_order_yakov_chimera_trophy_title`, `lz_order_yakov_common_tissue_descr`, `lz_order_yakov_controller_sample_descr`, `lz_order_yakov_controller_sample_title`, `lz_order_yakov_field_anatomy_descr`, `lz_order_yakov_field_meat_descr`, `lz_order_yakov_giant_organs_descr`.
- Changed: `lz_order_yakov_hunter_trophies_descr`, `lz_order_yakov_predator_tissue_descr`, `lz_order_yakov_psi_organs_descr`.

</details>

<details>
<summary>2026.11.27-dev.129</summary>

No localization XML files were added, changed, or removed.

</details>

<details>
<summary>2026.11.27-dev.128</summary>

No localization XML files were added, changed, or removed.

</details>

<details>
<summary>2026.11.27-dev.127</summary>

Added 124 French translations, updated 101 French translations, and changed one English label. No Russian strings changed, and no IDs were removed or renamed.

### English (eng)

**`gamedata/configs/text/eng/st_pf_vehicle_service.xml`**

- Changed `pf_vehicle_service_amount`: the vehicle fuel dialog button now reads “Drain” instead of “To drain”.

### French (fra)

**`ixr_addons/~pf-french/configs/text/fra/st_pf_accessibility_captions.xml`**

Added translations for visual sound captions:

- Option and positional labels: `pf_acc_option_sound_captions`, `pf_acc_direction_back`, `pf_acc_direction_front`, `pf_acc_direction_left`, `pf_acc_direction_right`, `pf_acc_distance`.
- Anomaly activity and detector signals: `pf_acc_anomaly`, `pf_acc_anomaly_many`, `pf_acc_artefact_detector`, `pf_acc_metal_detector`.
- Mutant sounds, including singular and plural captions: `pf_acc_mutant_attacking`, `pf_acc_mutant_attacking_many`, `pf_acc_mutant_dying`, `pf_acc_mutant_dying_many`, `pf_acc_mutant_eating`, `pf_acc_mutant_eating_many`, `pf_acc_mutant_generic`, `pf_acc_mutant_generic_many`, `pf_acc_mutant_injuring`, `pf_acc_mutant_injuring_many`, `pf_acc_mutant_step`, `pf_acc_mutant_step_many`, `pf_acc_mutant_talking`, `pf_acc_mutant_talking_many`.
- Stalker sounds, including singular and plural captions: `pf_acc_npc_attacking`, `pf_acc_npc_attacking_many`, `pf_acc_npc_dying`, `pf_acc_npc_dying_many`, `pf_acc_npc_eating`, `pf_acc_npc_eating_many`, `pf_acc_npc_generic`, `pf_acc_npc_generic_many`, `pf_acc_npc_injuring`, `pf_acc_npc_injuring_many`, `pf_acc_npc_step`, `pf_acc_npc_step_many`, `pf_acc_npc_talking`, `pf_acc_npc_talking_many`.

**`ixr_addons/~pf-french/configs/text/fra/st_pf_anomalous_boots.xml`**

- Added the Anomalous Boots name and description: `st_af_anomalous_boots_name`, `st_af_anomalous_boots_descr`.

**`ixr_addons/~pf-french/configs/text/fra/st_pf_anomaly_scanner.xml`**

Added translations for the M1 and M2 stationary anomaly-field scanners:

- Item names, descriptions, and encyclopedia entry: `pf_scanner_name`, `pf_scanner_desc`, `pf_scanner_m2_name`, `pf_scanner_m2_desc`, `pf_scanner_encyclopedia_text`.
- Installation, requirements, and feedback: `pf_scanner_install`, `pf_scanner_m1_installed`, `pf_scanner_m2_installed`, `pf_scanner_duplicate`, `pf_scanner_outside_field`, `pf_scanner_place_failed`, `pf_scanner_placed`, `pf_scanner_placement_changed`, `pf_scanner_too_far`.
- Replacing an M1 with an M2: `pf_scanner_replace_name`, `pf_scanner_replace_question`, `pf_scanner_replace_warning`, `pf_scanner_replaced`.
- Destruction prompts and feedback: `pf_scanner_destroy_complete`, `pf_scanner_destroy_progress`, `pf_scanner_destroy_question`, `pf_scanner_destroy_warning`, `pf_scanner_world_use`.
- M2 artifact marker hint: `pf_scanner_artifact_hint`.

**`ixr_addons/~pf-french/configs/text/fra/st_pf_dynamic_hud.xml`**

- Added the Dynamic HUD and character-status icon options: `pf_mod_opt_dynamic_hud`, `pf_mod_opt_hud_icons`, `pf_hud_icons_all`, `pf_hud_icons_effects`, `pf_hud_icons_inventory`.

**`ixr_addons/~pf-french/configs/text/fra/st_pf_hf_workbench.xml`**

Updated existing portable-workbench translations:

- Workbench item, placement, tabs, modes, selection, and availability: `pf_hf_workbench_item_name`, `pf_hf_workbench_item_desc`, `pf_hf_workbench_place`, `pf_hf_workbench_place_failed`, `pf_hf_tab_craft`, `pf_hf_tab_repair`, `pf_hf_craft_mode_create`, `pf_hf_craft_mode_disassemble`, `pf_hf_items_title`, `pf_hf_craft_detail_empty`, `pf_hf_no_upgrade_items`, `pf_hf_out_of_range`, `pf_hf_profile_medium`, `pf_hf_upgrade_repair_elsewhere`.
- Parts and materials: `pf_hf_ceramic_desc`, `pf_hf_dampers_name`, `pf_hf_dampers_desc`, `pf_hf_electronics_desc`, `pf_hf_oil_desc`, `pf_hf_plastic_desc`, `pf_hf_rubber_desc`, `pf_hf_scrap_desc`, `pf_hf_weapon_part_name`.
- Crafting effects and equipment properties: `pf_hf_craft_effect_anomaly_scanner`, `pf_hf_craft_effect_anomaly_scanner_m2`, `pf_hf_craft_effect_caliber`, `pf_hf_craft_effect_lead_insert`, `pf_hf_craft_effect_pouch`, `pf_hf_craft_effect_radio_beacon`, `pf_hf_craft_effect_weight`, `pf_hf_effect_prop_artefact`, `pf_hf_effect_prop_psy`, `pf_hf_effect_prop_tonnage`.
- Dismantling, material pools, and salvage: `pf_hf_disassemble_crafted_description`, `pf_hf_disassemble_description`, `pf_hf_disassemble_detector_pool`, `pf_hf_disassemble_empty`, `pf_hf_disassemble_failed`, `pf_hf_disassemble_pool_amount`, `pf_hf_disassemble_result_title`, `pf_hf_disassemble_unavailable`, `pf_hf_salvage_component_result`, `pf_hf_salvage_equipment_result`, `pf_hf_salvage_weapon_result`.

**`ixr_addons/~pf-french/configs/text/fra/st_pf_irc_chat.xml`**

Updated existing in-game IRC translations:

- Chat title, PDA tab, and encyclopedia: `pf_irc_title`, `pf_irc_tab`, `pf_irc_tab_hint`, `pf_irc_encyclopedia_pripyat4`, `pf_irc_encyclopedia_pripyat4_text`.
- Login, connection settings, and the network helper: `pf_irc_enter`, `pf_irc_nick`, `pf_irc_nick_in_use`, `pf_irc_login_hint`, `pf_irc_login_remember`, `pf_irc_login_title`, `pf_irc_auto_login_hint`, `pf_irc_enabled_option`, `pf_irc_enabled_hint`, `pf_irc_helper_required_note`, `pf_irc_connection_settings`, `pf_irc_profile_new`, `pf_irc_key`, `pf_irc_show_key_hint`, `pf_irc_registered_guard`, `pf_irc_required_modes`, `pf_irc_save_reconnect`.
- Connection states: `pf_irc_status_authorizing`, `pf_irc_status_blocked`, `pf_irc_status_connecting`, `pf_irc_status_reconnecting`, `pf_irc_status_starting`, `pf_irc_status_tls`.
- Input, channel, and private-chat errors: `pf_irc_error_address`, `pf_irc_error_bad_key`, `pf_irc_error_channel`, `pf_irc_error_helper_missing`, `pf_irc_error_identity_missing`, `pf_irc_error_key`, `pf_irc_error_modes`, `pf_irc_error_nick_invalid`, `pf_irc_error_port`, `pf_irc_error_private_missing`, `pf_irc_error_private_required`, `pf_irc_error_private_self`, `pf_irc_error_profile`, `pf_irc_error_too_long`, `pf_irc_error_unregistered`, `pf_irc_error_unverified`, `pf_irc_error_user_not_found`.
- Emoji, notifications, and participant controls: `pf_irc_emoji_toggle_hint`, `pf_irc_emoji_utf8_required`, `pf_irc_no_topic`, `pf_irc_notifications_private`, `pf_irc_private_messages_reserved`, `pf_irc_settings_note`, `pf_irc_mute`, `pf_irc_unmute`, `pf_irc_unmute_short`, `pf_irc_user_joined`, `pf_irc_user_left`.

**`ixr_addons/~pf-french/configs/text/fra/st_pf_vehicle_service.xml`**

- Changed `pf_vehicle_service_amount`: the fuel dialog button now reads “Siphonner” instead of “À siphonner”.
- Added component headings and status labels: `pf_vehicle_service_battery_heading`, `pf_vehicle_service_battery_stat`, `pf_vehicle_service_belt_heading`, `pf_vehicle_service_belt_stat`, `pf_vehicle_service_coolant_heading`, `pf_vehicle_service_coolant_stat`, `pf_vehicle_service_hull_heading`, `pf_vehicle_service_hull_stat`, `pf_vehicle_service_plugs_heading`, `pf_vehicle_service_plugs_stat`.
- Added service materials, quantities, and action labels: `pf_vehicle_service_item_count`, `pf_vehicle_service_materials`, `pf_vehicle_service_mineral_water`, `pf_vehicle_service_plain_water`, `pf_vehicle_service_rubber`, `pf_vehicle_service_scrap`, `pf_vehicle_service_spark_set`, `pf_vehicle_service_vehicle`, `pf_vehicle_service_waters`, `pf_vehicle_service_use`.
- Added names for the stock vehicle models: `pf_vehicle_service_model_veh_btr`, `pf_vehicle_service_model_veh_kamaz`, `pf_vehicle_service_model_veh_niva_g`, `pf_vehicle_service_model_veh_niva_w`, `pf_vehicle_service_model_veh_tr13`, `pf_vehicle_service_model_veh_uaz`, `pf_vehicle_service_model_veh_zaz`.
- Added names for the DCP vehicle models: `pf_vehicle_service_model_veh_dcp_brdm`, `pf_vehicle_service_model_veh_dcp_brdm_nogun`, `pf_vehicle_service_model_veh_dcp_btr`, `pf_vehicle_service_model_veh_dcp_gaz24`, `pf_vehicle_service_model_veh_dcp_kamaz_army`, `pf_vehicle_service_model_veh_dcp_kamaz_army_tent`, `pf_vehicle_service_model_veh_dcp_lada_2101`, `pf_vehicle_service_model_veh_dcp_lada_2107`, `pf_vehicle_service_model_veh_dcp_lada_2108`, `pf_vehicle_service_model_veh_dcp_lada_dead`, `pf_vehicle_service_model_veh_dcp_luaz`, `pf_vehicle_service_model_veh_dcp_mercedes_w123`, `pf_vehicle_service_model_veh_dcp_moskvich_2715`, `pf_vehicle_service_model_veh_dcp_moskvich_408`, `pf_vehicle_service_model_veh_dcp_moskvich_412`, `pf_vehicle_service_model_veh_dcp_niva`, `pf_vehicle_service_model_veh_dcp_niva_2329`, `pf_vehicle_service_model_veh_dcp_niva_green`, `pf_vehicle_service_model_veh_dcp_paz3206`, `pf_vehicle_service_model_veh_dcp_raf`, `pf_vehicle_service_model_veh_dcp_uaz`, `pf_vehicle_service_model_veh_dcp_uaz_broken`, `pf_vehicle_service_model_veh_dcp_uaz_van`, `pf_vehicle_service_model_veh_dcp_uaz_van_broken`, `pf_vehicle_service_model_veh_dcp_zaz965`, `pf_vehicle_service_model_veh_dcp_zaz968_2`, `pf_vehicle_service_model_veh_dcp_zil`, `pf_vehicle_service_model_veh_dcp_zil131`.

</details>

## French addon reference

| Path inside `ixr_addons/~pf-french` | Purpose |
| --- | --- |
| `addon.init` | Enables the addon and provides its metadata. |
| `configs/localization.ltx` | Registers `rus,eng,fra` in the `[string_table]` section. |
| `configs/text/fra/` | French string tables and XMLOverride fragments. |
| `configs/text/eng/st_pf_french_fallback.xml` | Additional English fallback strings. |
| `fonts/fra/` | French font files, including `default.ttf`. |
| `configs/ui/textures_descr/ui_pf_french_flag.xml` and `textures/ui/ui_pf_french_flag.dds` | Assets for the French shortcut in the main menu. |
| `ATTRIBUTION.txt` | Translation credits. |

[Browse the French addon in the dev.147 archive](https://github.com/hardcoon/chronicles-of-pripyat-ixray/tree/333e15f81b546f74ff4e02c9c7ed21b18c2a5f55/ixr_addons/~pf-french)

## Bundled Simplified Chinese addon

[ALittleHuman's Simplified Chinese addon](https://github.com/ALittleHuman/STALKER-Localization-Toolkit-2.x/releases/tag/chop_chs_localization) was prepared against `2026.11.26-dev.126`. It uses `ixr_addons/~pf-chs`, locale ID `chs`, UTF-8 XML tables, and locale-specific fonts. Later game builds can add or change strings; a missing translation falls back to the English entry with the same ID when it exists.

Starting with `2026.11.29-dev.131`, the full game and the delta bundle `~pf-chs`, its DLTX registrations, Chinese text, and locale-specific Pripyat Han TTFs made from [Noto Sans CJK SC](https://github.com/notofonts/noto-cjk/tree/Sans2.004). The [SIL Open Font License](https://github.com/hardcoon/chronicles-of-pripyat-ixray/blob/333e15f81b546f74ff4e02c9c7ed21b18c2a5f55/ixr_addons/~pf-chs/OFL-Noto-CJK.txt) is included. No separate download or Windows font is required. In the main menu, click the Chinese flag to select `chs`. The default language is unchanged. The flag appears only if the game can see `configs/mod_system_pf_chs.ltx`. Keep the current game's scripts and layouts if you also maintain an external translation.

### Patch the original dev.126 addon

The [CHS corrections patch](https://github.com/hardcoon/chronicles-of-pripyat-ixray/blob/333e15f81b546f74ff4e02c9c7ed21b18c2a5f55/localization-patches/chs-dev126.patch) targets the original dev.126 `ixr_addons.7z` with SHA-256 `a540b26f0ed9a04d3ace899dd5945a016c1bff07d0c68f6540aa0f8466b45f87`. It corrects Lua format strings, XMLOverride targets, and binding labels in the external addon's XML. It does not include fonts, register another locale, or add a second copy of the game's menu string table.

Start with a clean extraction. From the extracted directory containing `ixr_addons`, check and apply the patch before installing the addon. Replace the quoted path with the path to your copy of the patch.

```sh
git apply --check --ignore-space-change --whitespace=nowarn "/path/to/chs-dev126.patch"
git apply --ignore-space-change --whitespace=nowarn "/path/to/chs-dev126.patch"
```

If the check fails, use a fresh copy of the specified archive. Do not apply the patch a second time to an already corrected addon.

## Prepare a language addon

### 1. Choose a locale and create the folders

Use a short lowercase locale ID. Use it consistently in the language list, the text directory, and the font directory. This example uses `chs` for Simplified Chinese, as in the bundled addon. Use a different ID for a separate locale such as Traditional Chinese.

Here is a minimal layout for a Simplified Chinese addon.

```text
ixr_addons/
  ~pf-chs/
    addon.init
    configs/
      mod_system_pf_chs.ltx
      text/
        chs/
          st_pf_chs.xml
    fonts/
      chs/
        default.ttf
```

Save `addon.init` at the root of the addon. Replace the sample author name before sharing the pack.

```text
name: Simplified Chinese localization
author: Translator name
version: 1.0
description: Simplified Chinese text and fonts for Chronicles of Pripyat.
```

[IX-Ray addon documentation](https://ixray-team.github.io/ixray-1.6-stcop/en/addon-system/general-information.html)

### 2. Translate the XML string tables

Start with the English files from the installed game and its enabled addons. Use `zz_pf_field_archive.xml` for the project's custom main menu and `ui_st_mm.xml` for standard menu strings. The inventory below also lists item descriptions, dialogues, quests, and PDA files. If a file exists in several layers, work from the version loaded by the game and check for related XMLOverride fragments.

- Keep every `<string id="...">` value. Translate the text inside `<text>`. Use each ID once in the final tables for your locale.
- Keep the same number, type, and order of format specifiers that consume arguments. If a repair label receives condition first and item name second, leave `%d%%` before `%s`: `%d` takes the number, `%%` prints a literal percent sign, and `%s` takes the name. Reordering the specifiers can make Lua reject the string.
- Copy each `$$ACTION_...$$` binding token unchanged, including its identifier and both pairs of dollar signs. Preserve markup such as `%c[...]` and any `\n` sequences used for line breaks. Escape XML characters such as `&` as `&amp;`.
- Save new tables as UTF-8 and set the XML declaration to `encoding="UTF-8"`. Use ordinary table names such as `st_pf_chs.xml`.
- For an XMLOverride replacement, point the `mod_*.xml` filename at the correct base XML and make sure that base table loads in your locale. Put `override="replace"` on the matching `<string>` with the existing ID. A fragment without a loadable target will not apply. Put standalone strings in an ordinary table.
- Translate as much as you have ready. Missing and empty entries use the English entry for the same ID when it exists.

This example translates the custom **New Game** label and names the locale in the language selector. For a pack that includes both Chinese locales, give each locale its own tables.

```xml
<?xml version="1.0" encoding="UTF-8"?>
<string_table>
  <string id="pf_fa_new_game">
    <text>新游戏</text>
  </string>
  <string id="chs">
    <text>简体中文</text>
  </string>
</string_table>
```

[IX-Ray localization documentation](https://ixray-team.github.io/ixray-1.6-stcop/en/configs/localization.html) · [IX-Ray XMLOverride documentation](https://ixray-team.github.io/ixray-1.6-stcop/en/configs/xml-override.html)

### 3. Add the font files

Put a TTF with a Unicode character map in `fonts/chs/default.ttf`. The game tries the font family named in `fonts.ltx` inside the selected locale's font directory and uses that locale's `default.ttf` when the requested file is absent. Include all characters used by the translation, plus Latin letters, digits, and punctuation used by English fallback text, controls, and numbers.

Both Chinese writing systems work with the game's horizontal left-to-right UI. The shipped font atlas size is `4096 × 4096`. The engine loads the font's glyphs into the atlas when it initializes a UI font. A large CJK font can exceed the limit at larger font sizes and resolutions. If it does, use a TTF subset with the characters your pack needs and test the result in-game. Include the font's redistribution license with the pack.

[IX-Ray font documentation](https://ixray-team.github.io/ixray-1.6-stcop/en/interface/fonts.html)

### 4. Register and test the language

French supplies the base language list through `configs/localization.ltx`. This DLTX patch goes in the separate addon as `configs/mod_system_pf_chs.ltx`. It appends `chs` to the current `languages` list.

```ini
![string_table]
>languages = chs
```

If you want a translated name in the language list while English is selected, define the `chs` ID in a uniquely named English string table in your addon, with a value such as `Simplified Chinese`.

1. Install the addon folder directly under the game's `ixr_addons` directory and fully restart the game. Select the new entry under **Language** in the game options or enter `language chs` in the console. The main-menu flag shortcuts use separate UI assets and callbacks.
2. Check the main menu, inventory, dialogue, and PDA at the resolutions you plan to support. Look for missing glyphs, clipped text, poor line breaks, and incorrect substitutions in strings with placeholders.
3. Check one translated string and one English fallback string. Switch between languages and restart the game to check that the selection is saved. Include the tested game build and translation credits when you share the addon.

[IX-Ray DLTX documentation](https://ixray-team.github.io/ixray-1.6-stcop/en/configs/dltx.html)

## Translation files in 2026.11.26-dev.126

The lists below give the installed XML paths in the release manifest for the three selectable languages. They include the base game and bundled addons, with XMLOverride fragments listed at their installed paths. The same filename can appear in more than one layer. Translation coverage is determined by the string IDs that the game loads.

The French addon accounts for 201 of the 236 French XML paths. Use the English list as the source inventory for a new language. Base game files are available in the launcher installation. [Game installation instructions](README.md)

<details>
<summary>French (fra) · 236 XML paths</summary>

```text
gamedata/configs/text/fra/st_achievement.xml
gamedata/configs/text/fra/st_characters.xml
gamedata/configs/text/fra/st_dialog_manager.xml
gamedata/configs/text/fra/st_dialogs_jupiter.xml
gamedata/configs/text/fra/st_dialogs_pripyat.xml
gamedata/configs/text/fra/st_dialogs_zaton.xml
gamedata/configs/text/fra/st_dialogs.xml
gamedata/configs/text/fra/st_generate_fnames.xml
gamedata/configs/text/fra/st_generate_snames.xml
gamedata/configs/text/fra/st_items_artefacts.xml
gamedata/configs/text/fra/st_items_equipment.xml
gamedata/configs/text/fra/st_items_outfit.xml
gamedata/configs/text/fra/st_items_quest.xml
gamedata/configs/text/fra/st_items_weapons_upgrades.xml
gamedata/configs/text/fra/st_items_weapons.xml
gamedata/configs/text/fra/st_land_names.xml
gamedata/configs/text/fra/st_mp_mapdesc.xml
gamedata/configs/text/fra/st_mp_speechmenu.xml
gamedata/configs/text/fra/st_mp_teamdesc.xml
gamedata/configs/text/fra/st_quests_general.xml
gamedata/configs/text/fra/st_quests_jupiter.xml
gamedata/configs/text/fra/st_quests_pripyat.xml
gamedata/configs/text/fra/st_quests_zaton.xml
gamedata/configs/text/fra/st_subtitles.xml
gamedata/configs/text/fra/ui_st_credits.xml
gamedata/configs/text/fra/ui_st_inventory.xml
gamedata/configs/text/fra/ui_st_ixray.xml
gamedata/configs/text/fra/ui_st_keybinding.xml
gamedata/configs/text/fra/ui_st_loadscreen.xml
gamedata/configs/text/fra/ui_st_mm.xml
gamedata/configs/text/fra/ui_st_mp.xml
gamedata/configs/text/fra/ui_st_other.xml
gamedata/configs/text/fra/ui_st_pda.xml
gamedata/configs/text/fra/ui_st_screen.xml
ixr_addons/~pf-french/configs/text/fra/mod_st_characters_zzzz_pf_console_cleanup_windows1251.xml
ixr_addons/~pf-french/configs/text/fra/mod_st_items_weapons_pf_attachment_compat.xml
ixr_addons/~pf-french/configs/text/fra/mod_st_lz_iwp_flyaga_zzzz_pf_item_use_encoding.xml
ixr_addons/~pf-french/configs/text/fra/mod_st_lz_new_mechanics_zzzz_pf_item_use_encoding.xml
ixr_addons/~pf-french/configs/text/fra/mod_st_pf_door_qa_zzzz_pf_item_use_encoding.xml
ixr_addons/~pf-french/configs/text/fra/mod_st_pf_qa_point_logger_zzzz_pf_item_use_encoding.xml
ixr_addons/~pf-french/configs/text/fra/mod_st_pf_scientist_bunker_zzzz_pf_item_use_encoding.xml
ixr_addons/~pf-french/configs/text/fra/mod_st_pf_stash_qa_zzzz_pf_item_use_encoding.xml
ixr_addons/~pf-french/configs/text/fra/mod_st_pripyat_full_iwp_zzzz_pf_console_cleanup_windows1251.xml
ixr_addons/~pf-french/configs/text/fra/mod_ui_st_ixray_zzzz_pf_console_cleanup_utf8.xml
ixr_addons/~pf-french/configs/text/fra/mod_ui_st_ixray_zzzz_pf_console_cleanup_windows1251.xml
ixr_addons/~pf-french/configs/text/fra/mod_ui_st_keybinding_pf_vehicle_radio.xml
ixr_addons/~pf-french/configs/text/fra/mod_ui_st_keybinding_zzzz_pf_console_cleanup_utf8.xml
ixr_addons/~pf-french/configs/text/fra/mod_ui_st_loadscreen_zzzz_pf_console_cleanup_utf8.xml
ixr_addons/~pf-french/configs/text/fra/mod_ui_st_mm_zzzz_pf_console_cleanup_utf8.xml
ixr_addons/~pf-french/configs/text/fra/mod_ui_st_mm_zzzz_pf_console_cleanup_windows1251.xml
ixr_addons/~pf-french/configs/text/fra/mod_ui_st_other_zzzz_pf_console_cleanup_windows1251.xml
ixr_addons/~pf-french/configs/text/fra/mod_ui_st_pda_pf_pa_loners.xml
ixr_addons/~pf-french/configs/text/fra/mod_ui_st_screen_zzzz_pf_console_cleanup_utf8.xml
ixr_addons/~pf-french/configs/text/fra/mod_ui_st_screen_zzzz_pf_console_cleanup_windows1251.xml
ixr_addons/~pf-french/configs/text/fra/mod_zz_pripyat_full_overrides_pf_metal_detector_range.xml
ixr_addons/~pf-french/configs/text/fra/pf_news_debug.xml
ixr_addons/~pf-french/configs/text/fra/st_achievement.xml
ixr_addons/~pf-french/configs/text/fra/st_characters.xml
ixr_addons/~pf-french/configs/text/fra/st_cop_armor_indicators.xml
ixr_addons/~pf-french/configs/text/fra/st_dcp_vehicle_ammo.xml
ixr_addons/~pf-french/configs/text/fra/st_dialog_manager.xml
ixr_addons/~pf-french/configs/text/fra/st_dialogs_jupiter.xml
ixr_addons/~pf-french/configs/text/fra/st_dialogs_pripyat.xml
ixr_addons/~pf-french/configs/text/fra/st_dialogs_zaton.xml
ixr_addons/~pf-french/configs/text/fra/st_dialogs.xml
ixr_addons/~pf-french/configs/text/fra/st_generate_fnames.xml
ixr_addons/~pf-french/configs/text/fra/st_generate_snames.xml
ixr_addons/~pf-french/configs/text/fra/st_items_artefacts.xml
ixr_addons/~pf-french/configs/text/fra/st_items_dead_air_letters.xml
ixr_addons/~pf-french/configs/text/fra/st_items_equipment.xml
ixr_addons/~pf-french/configs/text/fra/st_items_mutant_parts_lz_nm.xml
ixr_addons/~pf-french/configs/text/fra/st_items_outfit.xml
ixr_addons/~pf-french/configs/text/fra/st_items_quest.xml
ixr_addons/~pf-french/configs/text/fra/st_items_weapons_upgrades.xml
ixr_addons/~pf-french/configs/text/fra/st_items_weapons.xml
ixr_addons/~pf-french/configs/text/fra/st_itm_minimod_lz_nm.xml
ixr_addons/~pf-french/configs/text/fra/st_land_names.xml
ixr_addons/~pf-french/configs/text/fra/st_lz_detector_batteries.xml
ixr_addons/~pf-french/configs/text/fra/st_lz_dynamic_surge_cover.xml
ixr_addons/~pf-french/configs/text/fra/st_lz_iwp_flyaga.xml
ixr_addons/~pf-french/configs/text/fra/st_lz_iwp_gasmasks.xml
ixr_addons/~pf-french/configs/text/fra/st_lz_new_mechanics.xml
ixr_addons/~pf-french/configs/text/fra/st_lz_nlc_art_cooking.xml
ixr_addons/~pf-french/configs/text/fra/st_lz_nlc_artifact_ui_labels.xml
ixr_addons/~pf-french/configs/text/fra/st_lz_orders_field_supplies.xml
ixr_addons/~pf-french/configs/text/fra/st_lz_orders_natural_artifacts.xml
ixr_addons/~pf-french/configs/text/fra/st_lz_pda_hacking.xml
ixr_addons/~pf-french/configs/text/fra/st_lz_pripyat_city_notes.xml
ixr_addons/~pf-french/configs/text/fra/st_mp_mapdesc.xml
ixr_addons/~pf-french/configs/text/fra/st_mp_speechmenu.xml
ixr_addons/~pf-french/configs/text/fra/st_mp_teamdesc.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_active_metal_detectors.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_anomalous_upgrades.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_beacon_dialogs.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_beacon_locator.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_beacon_safe_travel.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_binocular.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_buffer.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_camera.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_city_horrors.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_copyright_music.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_developer_achievement.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_developer_mode.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_door_qa.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_dynamic_stashes.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_emission_lamps.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_f1_item_spawner.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_garland.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hawaiian_stash_sales.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_appliances.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_building.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_bulb.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_campfire_cooking.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_campfires.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_cooked_meat.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_encyclopedia.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_even_more_items.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_expansion_items.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_expansion.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_furniture_items.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_furniture.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_interaction.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_map.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_map2.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_map3.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_native_doors.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_online_tv.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_radio_controls.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_radio_playlists.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_raw_meat.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_repair.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_stock.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_hf_workbench.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_interiors.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_inventory_ui_dialogs.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_irc_channel_controls.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_irc_chat.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_irc_multichannel.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_irc_network.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_irc_npcs.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_irc_profiles.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_irc_translate.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_jump_isolator.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_lore_coordinates.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_metal_detector.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_metal_part_repair_balance.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_minimap_settings.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_mod_options.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_monolith_hello.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_nes.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_nocturne_route.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_nocturne.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_novikov_anomaly_dialog.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_novikov_upgrade_access.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_npc_editor.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_ns.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_on_the_edge.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_pa_dialogs.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_pa_help.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_pa_options.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_pa_rumors.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_past_memorial.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_pda_achievements.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_pda_hacking_boot_ui.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_pda_player_stats.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_pda_vip.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_pda3d.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_photo_cards.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_photographer.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_proc_group_markers.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_puzzles_net.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_puzzles_solo.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_puzzles_unequal.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_puzzles_wordle.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_puzzles.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_qa_point_logger.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_quest_statistics_fixes.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_runtime_editor.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_save_integrity.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_scientist_bunker.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_shift_transfer.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_sleep_timelapse.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_sleepbag_balance.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_smoke.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_st_watch.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_stash_encyclopedia.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_stash_qa.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_stash_settings.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_story_continuation.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_story_documents.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_story_encounter.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_thirst.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_transparent_ui.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_travel.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_trees.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_unique_keys.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_user_gps.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_user_map_filter.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_user_map_markers.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_vehicle_hud.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_vehicle_service.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_vehicle_settings.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_video_settings.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_yanov_freedom_residents.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_yanov_nimble.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_yanov_nitro_services.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_yanov_radio.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_yanov_savka.xml
ixr_addons/~pf-french/configs/text/fra/st_pf_yanov.xml
ixr_addons/~pf-french/configs/text/fra/st_pripyat_full_iwp.xml
ixr_addons/~pf-french/configs/text/fra/st_pripyat_full_stashes.xml
ixr_addons/~pf-french/configs/text/fra/st_quests_general.xml
ixr_addons/~pf-french/configs/text/fra/st_quests_jupiter.xml
ixr_addons/~pf-french/configs/text/fra/st_quests_pripyat.xml
ixr_addons/~pf-french/configs/text/fra/st_quests_zaton.xml
ixr_addons/~pf-french/configs/text/fra/st_subtitles.xml
ixr_addons/~pf-french/configs/text/fra/ui_st_credits.xml
ixr_addons/~pf-french/configs/text/fra/ui_st_inventory.xml
ixr_addons/~pf-french/configs/text/fra/ui_st_ixray.xml
ixr_addons/~pf-french/configs/text/fra/ui_st_keybinding.xml
ixr_addons/~pf-french/configs/text/fra/ui_st_loadscreen.xml
ixr_addons/~pf-french/configs/text/fra/ui_st_mm.xml
ixr_addons/~pf-french/configs/text/fra/ui_st_mp.xml
ixr_addons/~pf-french/configs/text/fra/ui_st_other.xml
ixr_addons/~pf-french/configs/text/fra/ui_st_pda.xml
ixr_addons/~pf-french/configs/text/fra/ui_st_screen.xml
ixr_addons/~pf-french/configs/text/fra/zz_pf_field_archive.xml
ixr_addons/~pf-french/configs/text/fra/zz_pf_loading_thoughts.xml
ixr_addons/~pf-french/configs/text/fra/zz_pripyat_full_overrides.xml
ixr_addons/~pf-french/configs/text/fra/zzz_pf_experimental_far_view.xml
ixr_addons/~pf-french/configs/text/fra/zzz_pf_inventory_box_override.xml
ixr_addons/~pf-french/configs/text/fra/zzz_pf_loading_progress.xml
ixr_addons/~pf-french/configs/text/fra/zzz_pf_stash_statistics.xml
ixr_addons/~pf-french/configs/text/fra/zzzz_pf_vehicle_keybindings.xml
ixr_addons/~pf-french/configs/text/fra/zzzzzz_pf_singleplayer_keybindings.xml
ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/fra/zz_pf_field_archive.xml
```

</details>

<details>
<summary>English (eng) · 196 XML paths</summary>

```text
gamedata/configs/text/eng/mod_st_characters_zzzz_pf_console_cleanup_utf8.xml
gamedata/configs/text/eng/mod_ui_st_keybinding_zzzz_pf_console_cleanup_utf8.xml
gamedata/configs/text/eng/pf_news_debug.xml
gamedata/configs/text/eng/st_achievement.xml
gamedata/configs/text/eng/st_characters.xml
gamedata/configs/text/eng/st_dcp_vehicle_ammo.xml
gamedata/configs/text/eng/st_dialog_manager.xml
gamedata/configs/text/eng/st_dialogs_jupiter.xml
gamedata/configs/text/eng/st_dialogs_pripyat.xml
gamedata/configs/text/eng/st_dialogs_zaton.xml
gamedata/configs/text/eng/st_dialogs.xml
gamedata/configs/text/eng/st_generate_fnames.xml
gamedata/configs/text/eng/st_generate_snames.xml
gamedata/configs/text/eng/st_items_artefacts.xml
gamedata/configs/text/eng/st_items_dead_air_letters.xml
gamedata/configs/text/eng/st_items_equipment.xml
gamedata/configs/text/eng/st_items_outfit.xml
gamedata/configs/text/eng/st_items_quest.xml
gamedata/configs/text/eng/st_items_weapons_upgrades.xml
gamedata/configs/text/eng/st_items_weapons.xml
gamedata/configs/text/eng/st_land_names.xml
gamedata/configs/text/eng/st_mp_mapdesc.xml
gamedata/configs/text/eng/st_mp_speechmenu.xml
gamedata/configs/text/eng/st_mp_teamdesc.xml
gamedata/configs/text/eng/st_pf_active_metal_detectors.xml
gamedata/configs/text/eng/st_pf_copyright_music.xml
gamedata/configs/text/eng/st_pf_developer_achievement.xml
gamedata/configs/text/eng/st_pf_developer_mode.xml
gamedata/configs/text/eng/st_pf_door_qa.xml
gamedata/configs/text/eng/st_pf_dynamic_stashes.xml
gamedata/configs/text/eng/st_pf_hawaiian_stash_sales.xml
gamedata/configs/text/eng/st_pf_minimap_settings.xml
gamedata/configs/text/eng/st_pf_mod_options.xml
gamedata/configs/text/eng/st_pf_on_the_edge.xml
gamedata/configs/text/eng/st_pf_pda_achievements.xml
gamedata/configs/text/eng/st_pf_pda_player_stats.xml
gamedata/configs/text/eng/st_pf_pda_vip.xml
gamedata/configs/text/eng/st_pf_save_integrity.xml
gamedata/configs/text/eng/st_pf_scientist_bunker.xml
gamedata/configs/text/eng/st_pf_shift_transfer.xml
gamedata/configs/text/eng/st_pf_stash_qa.xml
gamedata/configs/text/eng/st_pf_stash_settings.xml
gamedata/configs/text/eng/st_pf_story_continuation.xml
gamedata/configs/text/eng/st_pf_story_documents.xml
gamedata/configs/text/eng/st_pf_story_encounter.xml
gamedata/configs/text/eng/st_pf_thirst.xml
gamedata/configs/text/eng/st_pf_user_map_markers.xml
gamedata/configs/text/eng/st_pf_vehicle_hud.xml
gamedata/configs/text/eng/st_pf_vehicle_service.xml
gamedata/configs/text/eng/st_pf_vehicle_settings.xml
gamedata/configs/text/eng/st_pf_video_settings.xml
gamedata/configs/text/eng/st_pf_yanov_freedom_residents.xml
gamedata/configs/text/eng/st_pf_yanov_nimble.xml
gamedata/configs/text/eng/st_pf_yanov.xml
gamedata/configs/text/eng/st_pripyat_full_iwp.xml
gamedata/configs/text/eng/st_pripyat_full_stashes.xml
gamedata/configs/text/eng/st_quests_general.xml
gamedata/configs/text/eng/st_quests_jupiter.xml
gamedata/configs/text/eng/st_quests_pripyat.xml
gamedata/configs/text/eng/st_quests_zaton.xml
gamedata/configs/text/eng/st_subtitles.xml
gamedata/configs/text/eng/ui_st_credits.xml
gamedata/configs/text/eng/ui_st_inventory.xml
gamedata/configs/text/eng/ui_st_ixray.xml
gamedata/configs/text/eng/ui_st_keybinding.xml
gamedata/configs/text/eng/ui_st_loadscreen.xml
gamedata/configs/text/eng/ui_st_mm.xml
gamedata/configs/text/eng/ui_st_mp.xml
gamedata/configs/text/eng/ui_st_other.xml
gamedata/configs/text/eng/ui_st_pda.xml
gamedata/configs/text/eng/ui_st_screen.xml
gamedata/configs/text/eng/zz_pripyat_full_overrides.xml
gamedata/configs/text/eng/zzz_pf_experimental_far_view.xml
gamedata/configs/text/eng/zzz_pf_stash_statistics.xml
gamedata/configs/text/eng/zzzz_pf_vehicle_keybindings.xml
gamedata/configs/text/eng/zzzzzz_pf_singleplayer_keybindings.xml
ixr_addons/~bodycam/configs/text/eng/st_pf_bodycam.xml
ixr_addons/~dynamic-hud/configs/text/eng/st_pf_dynamic_hud.xml
ixr_addons/~HideoutFurniture/configs/text/eng/mod_st_lz_new_mechanics_pf_hf_repair.xml
ixr_addons/~HideoutFurniture/configs/text/eng/mod_ui_st_keybinding_pf_vehicle_radio.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_appliances.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_building.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_bulb.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_campfire_cooking.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_campfires.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_cooked_meat.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_encyclopedia.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_even_more_items.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_expansion_items.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_expansion.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_furniture_items.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_furniture.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_interaction.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_map.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_map2.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_map3.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_native_doors.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_nf.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_online_tv.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_radio_controls.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_radio_playlists.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_raw_meat.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_stock.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_hf_workbench.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_runtime_editor.xml
ixr_addons/~HideoutFurniture/configs/text/eng/st_pf_yanov_savka.xml
ixr_addons/~irc-chat/configs/text/eng/st_pf_irc_channel_controls.xml
ixr_addons/~irc-chat/configs/text/eng/st_pf_irc_chat.xml
ixr_addons/~irc-chat/configs/text/eng/st_pf_irc_network.xml
ixr_addons/~irc-chat/configs/text/eng/st_pf_irc_profiles.xml
ixr_addons/~irc-chat/configs/text/eng/st_pf_irc_translate.xml
ixr_addons/~npc-scene/configs/text/eng/st_pf_npc_editor.xml
ixr_addons/~npc-scene/configs/text/eng/st_pf_ns.xml
ixr_addons/~pda3d/configs/text/eng/st_pf_pda3d.xml
ixr_addons/~pf-buffer/configs/text/eng/st_pf_buffer.xml
ixr_addons/~pf-echo/configs/text/eng/st_pf_city_horrors.xml
ixr_addons/~pf-emission-lamps/configs/text/eng/st_pf_emission_lamps.xml
ixr_addons/~pf-french/configs/text/eng/st_pf_french_fallback.xml
ixr_addons/~pf-garland/configs/text/eng/st_pf_garland.xml
ixr_addons/~pf-interiors/configs/text/eng/st_pf_interiors.xml
ixr_addons/~pf-nocturne-check/configs/text/eng/st_pf_nocturne_route.xml
ixr_addons/~pf-pa-quests/configs/text/eng/st_pf_paq.xml
ixr_addons/~pf-photo-cards/configs/text/eng/st_pf_photo_cards.xml
ixr_addons/~pf-photo-story/configs/text/eng/st_pf_camera.xml
ixr_addons/~pf-photo-story/configs/text/eng/st_pf_past_memorial.xml
ixr_addons/~pf-photo-story/configs/text/eng/st_pf_photographer.xml
ixr_addons/~pf-pseudo-alife/configs/text/eng/st_pf_irc_npcs.xml
ixr_addons/~pf-pseudo-alife/configs/text/eng/st_pf_pa_dialogs.xml
ixr_addons/~pf-pseudo-alife/configs/text/eng/st_pf_pa_help.xml
ixr_addons/~pf-pseudo-alife/configs/text/eng/st_pf_pa_options.xml
ixr_addons/~pf-pseudo-alife/configs/text/eng/st_pf_pa_rumors.xml
ixr_addons/~pf-transparent-ui/configs/text/eng/st_pf_transparent_ui.xml
ixr_addons/~pf-travel/configs/text/eng/st_pf_travel.xml
ixr_addons/~pf-trees/configs/text/eng/st_pf_trees.xml
ixr_addons/~sleep-lapse/configs/text/eng/st_pf_sleep_timelapse.xml
ixr_addons/~smoke/configs/text/eng/st_pf_smoke.xml
ixr_addons/~sss/configs/text/eng/st_pf_sss.xml
ixr_addons/~st-watch/configs/text/eng/st_pf_st_watch.xml
ixr_addons/ixray-stcop-wp-3.7-based-r1.0/configs/text/eng/st_dialogs_zaton.xml
ixr_addons/ixray-stcop-wp-3.7-based-r1.0/configs/text/eng/st_items_outfit.xml
ixr_addons/ixray-stcop-wp-3.7-based-r1.0/configs/text/eng/st_items_weapons.xml
ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_items_mutant_parts_lz_nm.xml
ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_itm_minimod_lz_nm.xml
ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_lz_detector_batteries.xml
ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_lz_dynamic_surge_cover.xml
ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_lz_iwp_flyaga.xml
ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_lz_iwp_gasmasks.xml
ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_lz_new_mechanics.xml
ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_pf_beacon_locator.xml
ixr_addons/zz_lz-new-mechanics/configs/text/eng/st_pf_beacon_safe_travel.xml
ixr_addons/zzz_lz-pda-hacking/configs/text/eng/st_lz_pda_hacking.xml
ixr_addons/zzz_lz-pda-hacking/configs/text/eng/st_pf_pda_hacking_boot_ui.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_cop_armor_indicators.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_nlc_art_cooking.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_nlc_artifact_ui_labels.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_nlc_natural_artifacts.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_orders_field_supplies.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_orders_natural_artifacts.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_lz_pripyat_city_notes.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_anomalous_upgrades.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_beacon_dialogs.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_binocular.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_metal_part_repair_balance.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_monolith_hello.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_novikov_upgrade_access.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_sleepbag_balance.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_stash_encyclopedia.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/eng/st_pf_yanov_nitro_services.xml
ixr_addons/zzzzzzzzz_pf-qa-point-logger/configs/text/eng/st_pf_qa_point_logger.xml
ixr_addons/zzzzzzzzzz_pf-inventory-ui-la-visual-dev/configs/text/eng/st_pf_inventory_ui_dialogs.xml
ixr_addons/zzzzzzzzzz_pf-lore-coordinate-note/configs/text/eng/st_pf_lore_coordinates.xml
ixr_addons/zzzzzzzzzz_pf-procedural-anomalies-test/configs/text/eng/st_pf_novikov_anomaly_dialog.xml
ixr_addons/zzzzzzzzzz_pf-procedural-anomalies-test/configs/text/eng/st_pf_proc_group_markers.xml
ixr_addons/zzzzzzzzzzz_pf-jump-isolator/configs/text/eng/st_pf_jump_isolator.xml
ixr_addons/zzzzzzzzzzzz_pf-unique-keys/configs/text/eng/st_pf_unique_keys.xml
ixr_addons/zzzzzzzzzzzzzzz_pf-f1-item-spawner/configs/text/eng/st_pf_f1_item_spawner.xml
ixr_addons/zzzzzzzzzzzzzzzz_pf-irc-chat/configs/text/eng/st_pf_irc_chat.xml
ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/eng/mod_ui_st_ixray_zzzz_pf_console_cleanup_utf8.xml
ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/eng/mod_ui_st_mm_zzzz_pf_console_cleanup_utf8.xml
ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/eng/zz_pf_field_archive.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzz_pf-yanov-radio/configs/text/eng/st_pf_yanov_radio.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzz_pf-weapon-attachment-compat/configs/text/eng/mod_st_items_weapons_pf_attachment_compat.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/eng/st_pf_nes.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/eng/st_pf_puzzles_net.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/eng/st_pf_puzzles_solo.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/eng/st_pf_puzzles_unequal.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/eng/st_pf_puzzles_wordle.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/eng/st_pf_puzzles.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-user-map-filter/configs/text/eng/st_pf_user_map_filter.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzz_pf-user-gps-coordinates/configs/text/eng/st_pf_user_gps.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-quest-statistics-fixes/configs/text/eng/st_pf_quest_statistics_fixes.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomaly-scanner/configs/text/eng/st_pf_anomaly_scanner.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomaly-scanner/configs/text/eng/st_pf_guardian_city_notes.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomalous-boots/configs/text/eng/mod_st_lz_new_mechanics_pf_anomalous_boots.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomalous-boots/configs/text/eng/st_pf_anomalous_boots.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-accessibility-captions/configs/text/eng/st_pf_accessibility_captions.xml
```

</details>

<details>
<summary>Russian (rus) · 188 XML paths</summary>

```text
gamedata/configs/text/rus/mod_st_characters_zzzz_pf_console_cleanup_windows1251.xml
gamedata/configs/text/rus/mod_st_pf_door_qa_zzzz_pf_item_use_encoding.xml
gamedata/configs/text/rus/mod_st_pf_scientist_bunker_zzzz_pf_item_use_encoding.xml
gamedata/configs/text/rus/mod_st_pf_stash_qa_zzzz_pf_item_use_encoding.xml
gamedata/configs/text/rus/mod_st_pripyat_full_iwp_zzzz_pf_console_cleanup_windows1251.xml
gamedata/configs/text/rus/mod_ui_st_ixray_zzzz_pf_console_cleanup_windows1251.xml
gamedata/configs/text/rus/mod_ui_st_keybinding_zzzz_pf_console_cleanup_utf8.xml
gamedata/configs/text/rus/mod_ui_st_loadscreen_zzzz_pf_console_cleanup_utf8.xml
gamedata/configs/text/rus/mod_ui_st_mm_zzzz_pf_console_cleanup_windows1251.xml
gamedata/configs/text/rus/mod_ui_st_other_zzzz_pf_console_cleanup_windows1251.xml
gamedata/configs/text/rus/mod_ui_st_screen_zzzz_pf_console_cleanup_windows1251.xml
gamedata/configs/text/rus/pf_news_debug.xml
gamedata/configs/text/rus/st_dcp_vehicle_ammo.xml
gamedata/configs/text/rus/st_items_dead_air_letters.xml
gamedata/configs/text/rus/st_pf_active_metal_detectors.xml
gamedata/configs/text/rus/st_pf_copyright_music.xml
gamedata/configs/text/rus/st_pf_developer_achievement.xml
gamedata/configs/text/rus/st_pf_developer_mode.xml
gamedata/configs/text/rus/st_pf_door_qa.xml
gamedata/configs/text/rus/st_pf_dynamic_stashes.xml
gamedata/configs/text/rus/st_pf_hawaiian_stash_sales.xml
gamedata/configs/text/rus/st_pf_metal_detector.xml
gamedata/configs/text/rus/st_pf_minimap_settings.xml
gamedata/configs/text/rus/st_pf_mod_options.xml
gamedata/configs/text/rus/st_pf_on_the_edge.xml
gamedata/configs/text/rus/st_pf_pda_achievements.xml
gamedata/configs/text/rus/st_pf_pda_player_stats.xml
gamedata/configs/text/rus/st_pf_pda_vip.xml
gamedata/configs/text/rus/st_pf_save_integrity.xml
gamedata/configs/text/rus/st_pf_scientist_bunker.xml
gamedata/configs/text/rus/st_pf_shift_transfer.xml
gamedata/configs/text/rus/st_pf_stash_qa.xml
gamedata/configs/text/rus/st_pf_stash_settings.xml
gamedata/configs/text/rus/st_pf_story_continuation.xml
gamedata/configs/text/rus/st_pf_story_documents.xml
gamedata/configs/text/rus/st_pf_story_encounter.xml
gamedata/configs/text/rus/st_pf_thirst.xml
gamedata/configs/text/rus/st_pf_user_map_markers.xml
gamedata/configs/text/rus/st_pf_vehicle_hud.xml
gamedata/configs/text/rus/st_pf_vehicle_service.xml
gamedata/configs/text/rus/st_pf_vehicle_settings.xml
gamedata/configs/text/rus/st_pf_video_settings.xml
gamedata/configs/text/rus/st_pf_yanov_freedom_residents.xml
gamedata/configs/text/rus/st_pf_yanov_nimble.xml
gamedata/configs/text/rus/st_pf_yanov.xml
gamedata/configs/text/rus/st_pripyat_full_iwp.xml
gamedata/configs/text/rus/st_pripyat_full_stashes.xml
gamedata/configs/text/rus/ui_st_inventory.xml
gamedata/configs/text/rus/ui_st_ixray.xml
gamedata/configs/text/rus/ui_st_loadscreen.xml
gamedata/configs/text/rus/ui_st_mm.xml
gamedata/configs/text/rus/zz_pf_loading_thoughts.xml
gamedata/configs/text/rus/zz_pripyat_full_overrides.xml
gamedata/configs/text/rus/zzz_pf_experimental_far_view.xml
gamedata/configs/text/rus/zzz_pf_inventory_box_override.xml
gamedata/configs/text/rus/zzz_pf_loading_progress.xml
gamedata/configs/text/rus/zzz_pf_stash_statistics.xml
gamedata/configs/text/rus/zzzz_pf_vehicle_keybindings.xml
gamedata/configs/text/rus/zzzzzz_pf_singleplayer_keybindings.xml
ixr_addons/~bodycam/configs/text/rus/st_pf_bodycam.xml
ixr_addons/~dynamic-hud/configs/text/rus/st_pf_dynamic_hud.xml
ixr_addons/~HideoutFurniture/configs/text/rus/mod_st_lz_new_mechanics_pf_hf_repair.xml
ixr_addons/~HideoutFurniture/configs/text/rus/mod_ui_st_keybinding_pf_vehicle_radio.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_appliances.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_building.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_bulb.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_campfire_cooking.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_campfires.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_cooked_meat.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_encyclopedia.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_even_more_items.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_expansion_items.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_expansion.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_furniture_items.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_furniture.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_interaction.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_map.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_map2.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_map3.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_native_doors.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_nf.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_online_tv.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_radio_controls.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_radio_playlists.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_raw_meat.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_stock.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_hf_workbench.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_runtime_editor.xml
ixr_addons/~HideoutFurniture/configs/text/rus/st_pf_yanov_savka.xml
ixr_addons/~irc-chat/configs/text/rus/st_pf_irc_channel_controls.xml
ixr_addons/~irc-chat/configs/text/rus/st_pf_irc_chat.xml
ixr_addons/~irc-chat/configs/text/rus/st_pf_irc_multichannel.xml
ixr_addons/~irc-chat/configs/text/rus/st_pf_irc_network.xml
ixr_addons/~irc-chat/configs/text/rus/st_pf_irc_profiles.xml
ixr_addons/~irc-chat/configs/text/rus/st_pf_irc_translate.xml
ixr_addons/~npc-scene/configs/text/rus/mod_st_pf_npc_editor_zzzz_pf_item_use_encoding.xml
ixr_addons/~npc-scene/configs/text/rus/st_pf_npc_editor.xml
ixr_addons/~npc-scene/configs/text/rus/st_pf_ns.xml
ixr_addons/~pda3d/configs/text/rus/st_pf_pda3d.xml
ixr_addons/~pf-buffer/configs/text/rus/st_pf_buffer.xml
ixr_addons/~pf-echo/configs/text/rus/st_pf_city_horrors.xml
ixr_addons/~pf-emission-lamps/configs/text/rus/st_pf_emission_lamps.xml
ixr_addons/~pf-garland/configs/text/rus/st_pf_garland.xml
ixr_addons/~pf-interiors/configs/text/rus/st_pf_interiors.xml
ixr_addons/~pf-nocturne-check/configs/text/rus/st_pf_nocturne_route.xml
ixr_addons/~pf-nocturne/configs/text/rus/st_pf_nocturne.xml
ixr_addons/~pf-pa-quests/configs/text/rus/st_pf_paq.xml
ixr_addons/~pf-photo-cards/configs/text/rus/st_pf_photo_cards.xml
ixr_addons/~pf-photo-story/configs/text/rus/st_pf_camera.xml
ixr_addons/~pf-photo-story/configs/text/rus/st_pf_past_memorial.xml
ixr_addons/~pf-photo-story/configs/text/rus/st_pf_photographer.xml
ixr_addons/~pf-pseudo-alife/configs/text/rus/mod_ui_st_pda_pf_pa_loners.xml
ixr_addons/~pf-pseudo-alife/configs/text/rus/st_pf_irc_npcs.xml
ixr_addons/~pf-pseudo-alife/configs/text/rus/st_pf_pa_dialogs.xml
ixr_addons/~pf-pseudo-alife/configs/text/rus/st_pf_pa_help.xml
ixr_addons/~pf-pseudo-alife/configs/text/rus/st_pf_pa_options.xml
ixr_addons/~pf-pseudo-alife/configs/text/rus/st_pf_pa_rumors.xml
ixr_addons/~pf-transparent-ui/configs/text/rus/st_pf_transparent_ui.xml
ixr_addons/~pf-travel/configs/text/rus/st_pf_travel.xml
ixr_addons/~pf-trees/configs/text/rus/st_pf_trees.xml
ixr_addons/~sleep-lapse/configs/text/rus/st_pf_sleep_timelapse.xml
ixr_addons/~smoke/configs/text/rus/st_pf_smoke.xml
ixr_addons/~sss/configs/text/rus/st_pf_sss.xml
ixr_addons/~st-watch/configs/text/rus/st_pf_st_watch.xml
ixr_addons/ixray-stcop-wp-3.7-based-r1.0/configs/text/rus/mod_st_dialogs_zaton_stcopwp.xml
ixr_addons/ixray-stcop-wp-3.7-based-r1.0/configs/text/rus/st_items_outfit.xml
ixr_addons/ixray-stcop-wp-3.7-based-r1.0/configs/text/rus/st_items_weapons_stcopwp.xml
ixr_addons/ixray-stcop-wp-3.7-based-r1.0/configs/text/rus/st_items_weapons.xml
ixr_addons/zz_lz-new-mechanics/configs/text/rus/mod_st_lz_iwp_flyaga_zzzz_pf_item_use_encoding.xml
ixr_addons/zz_lz-new-mechanics/configs/text/rus/mod_st_lz_new_mechanics_zzzz_pf_item_use_encoding.xml
ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_items_mutant_parts_lz_nm.xml
ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_itm_minimod_lz_nm.xml
ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_lz_detector_batteries.xml
ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_lz_dynamic_surge_cover.xml
ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_lz_iwp_flyaga.xml
ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_lz_iwp_gasmasks.xml
ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_lz_new_mechanics.xml
ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_pf_beacon_locator.xml
ixr_addons/zz_lz-new-mechanics/configs/text/rus/st_pf_beacon_safe_travel.xml
ixr_addons/zzz_lz-pda-hacking/configs/text/rus/st_lz_pda_hacking.xml
ixr_addons/zzz_lz-pda-hacking/configs/text/rus/st_pf_pda_hacking_boot_ui.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/mod_zz_pripyat_full_overrides_pf_metal_detector_range.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_cop_armor_indicators.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_nlc_art_cooking.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_nlc_artifact_ui_labels.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_nlc_natural_artifacts.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_orders_field_supplies.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_orders_natural_artifacts.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_lz_pripyat_city_notes.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_anomalous_upgrades.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_beacon_dialogs.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_binocular.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_metal_part_repair_balance.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_monolith_hello.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_novikov_upgrade_access.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_sleepbag_balance.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_stash_encyclopedia.xml
ixr_addons/zzzzzzzzz_lz-nlc-art-cooking-dev/configs/text/rus/st_pf_yanov_nitro_services.xml
ixr_addons/zzzzzzzzz_pf-qa-point-logger/configs/text/rus/mod_st_pf_qa_point_logger_zzzz_pf_item_use_encoding.xml
ixr_addons/zzzzzzzzz_pf-qa-point-logger/configs/text/rus/st_pf_qa_point_logger.xml
ixr_addons/zzzzzzzzzz_pf-inventory-ui-la-visual-dev/configs/text/rus/st_pf_inventory_ui_dialogs.xml
ixr_addons/zzzzzzzzzz_pf-lore-coordinate-note/configs/text/rus/st_pf_lore_coordinates.xml
ixr_addons/zzzzzzzzzz_pf-procedural-anomalies-test/configs/text/rus/st_pf_novikov_anomaly_dialog.xml
ixr_addons/zzzzzzzzzz_pf-procedural-anomalies-test/configs/text/rus/st_pf_proc_group_markers.xml
ixr_addons/zzzzzzzzzzz_pf-jump-isolator/configs/text/rus/st_pf_jump_isolator.xml
ixr_addons/zzzzzzzzzzzz_pf-unique-keys/configs/text/rus/st_pf_unique_keys.xml
ixr_addons/zzzzzzzzzzzzzzz_pf-f1-item-spawner/configs/text/rus/st_pf_f1_item_spawner.xml
ixr_addons/zzzzzzzzzzzzzzzz_pf-irc-chat/configs/text/rus/st_pf_irc_chat.xml
ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/rus/mod_ui_st_ixray_zzzz_pf_console_cleanup_utf8.xml
ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/rus/mod_ui_st_mm_zzzz_pf_console_cleanup_utf8.xml
ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/rus/mod_ui_st_screen_zzzz_pf_console_cleanup_utf8.xml
ixr_addons/zzzzzzzzzzzzzzzzzz_pf-field-archive-menu/configs/text/rus/zz_pf_field_archive.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzz_pf-yanov-radio/configs/text/rus/st_pf_yanov_radio.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzz_pf-weapon-attachment-compat/configs/text/rus/mod_st_items_weapons_pf_attachment_compat.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/rus/st_pf_nes.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/rus/st_pf_puzzles_net.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/rus/st_pf_puzzles_solo.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/rus/st_pf_puzzles_unequal.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/rus/st_pf_puzzles_wordle.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-puzzles/configs/text/rus/st_pf_puzzles.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzz_pf-user-map-filter/configs/text/rus/st_pf_user_map_filter.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzz_pf-user-gps-coordinates/configs/text/rus/st_pf_user_gps.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-quest-statistics-fixes/configs/text/rus/st_pf_quest_statistics_fixes.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomaly-scanner/configs/text/rus/st_pf_anomaly_scanner.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomaly-scanner/configs/text/rus/st_pf_guardian_city_notes.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomalous-boots/configs/text/rus/mod_st_lz_new_mechanics_pf_anomalous_boots.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-anomalous-boots/configs/text/rus/st_pf_anomalous_boots.xml
ixr_addons/zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz_pf-accessibility-captions/configs/text/rus/st_pf_accessibility_captions.xml
```

</details>
