<h1 align="center">JayLu Attributes Restore</h1>

<p align="center">
  <strong>Store Lucia's and Jason's looks and attributes in GTA VI on PS5, and restore them whenever you want, from a browser.</strong><br>
  JayLu = Jason + Lucia
</p>

<p align="center">
  <code>PPSA01547</code> &nbsp;&middot;&nbsp;
  <code>v01.003.001</code> &nbsp;&middot;&nbsp;
  <code>jailbroken PS5</code> &nbsp;&middot;&nbsp;
  <code>requires Garlic SaveMgr</code>
</p>

<p align="center">
  <a href="../../releases/latest"><img src="https://img.shields.io/github/v/release/gabriel-bogo/jaylu-attributes-restore?label=release&color=ff5c9c" alt="Latest release"></a>
  <a href="../../releases"><img src="https://img.shields.io/github/downloads/gabriel-bogo/jaylu-attributes-restore/total?label=downloads&color=ffb05c" alt="Downloads"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/licence-GPL%20v3-5b3a78" alt="GPL v3 licence"></a>
</p>

<p align="center"><a href="README.md">Português</a> &nbsp;&middot;&nbsp; <a href="../../releases/latest">Download</a> &nbsp;&middot;&nbsp; <a href="#installation">Install</a> &nbsp;&middot;&nbsp; <a href="#how-to-use">Use</a> &nbsp;&middot;&nbsp; <a href="#troubleshooting">Troubleshooting</a></p>

<p align="center">
  <img src="docs/painel.png" width="250" alt="Main screen: chosen slot, Lucia, Jason, relationship and criminal profile">
  <img src="docs/confirmar.png" width="250" alt="Confirmation listing what will be restored">
  <img src="docs/detalhe.png" width="250" alt="Item by item comparison of the save and the default">
</p>

---

> [!IMPORTANT]
> **[Garlic SaveMgr](https://github.com/earthonion/garlic-savemgr) is required.** JayLu can't open a save on its own: Garlic decrypts, mounts and closes the save on the console. It must be **installed and running** (port 8082) before you use JayLu. Without it the panel opens, but it can't read or change anything.

> [!WARNING]
> **Keep a copy of your saves outside the console before you start.** JayLu makes a backup before every write, but editing saves always carries risk. Use it at your own risk, in story mode only, and keep the console off PSN.

> [!NOTE]
> The panel is in Portuguese only. The button names are translated below.

## What it is

In GTA VI, the characters' bodies, skills, relationship and criminal profile change as you play. If you set Lucia and Jason up the way you like, you lose part of it over time or redo it in a save editor.

JayLu handles that on the PS5 itself. Set the characters up, tap **Guardar** (store), and that becomes your **default**. When something changes, open the panel on your phone, see what is different and tap **Restaurar** (restore). Only the items you pick go back. Missions, money, cars, the map and the rest of your progress are not touched.

```mermaid
flowchart LR
  A[Phone or PC<br>browser] -->|port 8095| B[JayLu<br>on the PS5]
  B -->|port 8082| C[Garlic SaveMgr<br>on the PS5]
  C --> D[(GTA VI<br>save)]
  B --> E[(Your default<br>and backups)]
```

## Features

- **Restore by item and by character**: only Jason's tattoos, or only Lucia's body, and nothing else.
- **Store by item**: like the new hair? Store just the hair and keep the rest of your default.
- **Full comparison** of save and default, including every body control, with changes highlighted.
- **One tap to select everything that changed.**
- **All manual slots**, with mission name, percentage, date, time and each character's face.
- **Face names**: knows more than 1,300 faces of the game.
- **Relationship and criminal profile shown like in the game**, with level name and score.
- **One default per PS5 user.** Only the active user's saves are visible.
- **Go back to the previous default** with one button.
- **Your own pictures** for the characters and the header. They stay on the console.
- **Backup before every write**, and a check afterwards.

## What it stores and restores

| Item | Lucia | Jason | Includes |
|---|:---:|:---:|---|
| **Relationship** | shared | shared | points (0 to 100) and level (1 to 4) |
| **Criminal profile** | ✔ | ✔ | score (-100 to 10) and breaking point (0 to 3) |
| **Face and skin** | ✔ | ✔ | face, skin tone and related pieces such as eyes, brows, lashes, hands and feet |
| **Body** | ✔ | ✔ | the muscle, weight and shape controls of each region |
| **Hairstyle and hair colour** | ✔ | ✔ | two separate items |
| **Beard and beard colour** | | ✔ | two separate items |
| **Make-up** | ✔ | | all pieces |
| **Nails** | ✔ | | the chosen style |
| **Tattoos** | ✔ | ✔ | all worn tattoos |
| **Earrings and piercings** | ✔ | ✔ | all pieces |
| **Swimwear** | ✔ | ✔ | the pieces stored as swimwear |
| **Saved outfit** | ✔ | | the wardrobe's saved outfit |
| **Strength** | ✔ | ✔ | level (Lucia up to 5, Jason up to 4) |
| **Stamina** | ✔ | ✔ | level (1 to 4) and bar (up to 100) |
| **Focus** | ✔ | ✔ | level (1 to 4) and bar (up to 100) |
| **Health** | ✔ | ✔ | bar (up to 100) |
| **Melee stamina** | ✔ | ✔ | bar (up to 100) |
| **Weight** | ✔ | ✔ | level (1 to 4) |

## Requirements

| | What it is for |
|---|---|
| **Jailbroken PS5** that runs `.elf` payloads | running JayLu |
| **[Garlic SaveMgr](https://github.com/earthonion/garlic-savemgr)** by earthonion, **required** | opening and closing the save. Keep it running while you use JayLu |
| **GTA VI** with at least one manual save | JayLu doesn't create saves |
| **A phone, tablet or PC** on the same network | opening the panel |
| [Payload Manager](https://github.com/itsPLK/ps5-payload-manager), optional but recommended | installing and starting both payloads |

## Compatibility

| | Status |
|---|---|
| `PPSA01547` 01.003.001, firmware 14.42 | ✅ Storing and restoring worked with version 3.1 |
| `PPSA01547`, other game versions | ❔ Untested |
| `PPSA38500` and `PPSA29660` | ❔ Recognised by the payload, untested |
| Other firmware | ❔ Untested |
| Garlic SaveMgr | ✅ 2.0.8. Other versions untested |

> [!NOTE]
> Version **3.2**, the first public one, was tested on a computer only, with copies of real saves and a simulated Garlic. It writes the save the same way as 3.1, which ran on the console above. If you try another combination, please open an [issue](../../issues) with the game edition and version, firmware and Garlic version.

## Installation

### 1. Garlic SaveMgr

1. In Payload Manager, open the payload list and install **garlic-savemgr** from the official repository, or get it from [earthonion/garlic-savemgr](https://github.com/earthonion/garlic-savemgr/releases).
2. Start it.
3. Open `http://PS5-IP:8082` in a browser. If its page shows, it's ready.

### 2. JayLu

1. Download `jaylu-attributes-restore_v3.2.elf` from [Releases](../../releases/latest).
2. Send it to the console:
   - **Payload Manager:** open `http://PS5-IP:8084`, go to the payload management page, press the upload button and pick the file.
   - **Without it:** send the `.elf` to your ELF loader, as you do with other payloads.
3. Start JayLu. A notification on the TV shows the panel's address.

**To update**, close the old panel, upload the new version and accept replacing it. Your default, backups and pictures stay.

## How to use

**Before each use:** save and **close GTA VI**, start **Garlic SaveMgr**, then **JayLu**, and open `http://PS5-IP:8095`. Wait for "Jogo fechado. Pronto para usar." (game closed, ready).

### First time: store your default

1. Tap **Trocar** (change) and choose the slot where the characters look the way you like.
2. With **Lucia** selected, tap **Marcar os sem padrão** (select items with no default), or tick items one by one.
3. Tap **Jason** and repeat. Lucia's items stay selected.
4. Tap **Guardar** (store) and confirm. The save doesn't change.

### When something changes: restore

1. Choose the slot to fix.
2. Tap **Marcar o que mudou** (select what changed), for Lucia and for Jason.
3. Tap **Restaurar** (restore), check the list and confirm. It can take up to a minute. Don't open the game.
4. When it says "Restaurado e conferido" (restored and checked), open the game and **load that slot**.

> [!TIP]
> Load the slot from the game's menu. **Continue** opens the autosave, which JayLu doesn't change.

### Buttons

| Button | Meaning |
|---|---|
| **Trocar** | choose another slot |
| **Só o que mudou** / **Mostrar tudo** | show only what changed / show everything |
| **Marcar o que mudou** | select what changed |
| **Marcar os sem padrão** | select items with no default yet |
| **Guardar** | store the selected items as your default |
| **Restaurar** | restore the selected items |
| **Voltar ao padrão anterior** | go back to the previous default |
| **Fotos e fundo** | pictures and background |
| **Fechar o painel** | close the panel |
| **Igual** / **Mudou** / **Sem padrão** | same / changed / no default |

## How it protects your save

1. **Active user only.** Other users' saves are neither read nor changed.
2. **Chosen slot only.** No other save is written.
3. **Nothing while a game is open**, or when it can't tell.
4. **Backup first.** The slot is copied and checked before writing. No backup, no write.
5. **Only the right parts.** The new file is opened again to make sure nothing outside its items changed.
6. **Check on the console.** After writing, it closes the save, opens it again and compares.
7. **Rollback.** If the write fails, it puts the original back. If that fails too, it tells you not to open the game and where the backup is.

> [!CAUTION]
> The panel has no password. Any device on your network can open it while it runs. Use a trusted network and close the panel when you're done.

## Known limits

- **Autosave** is not read or changed.
- **Maximum strength** needs weight at level 1. Restoring it adjusts the weight too, and the panel says so.
- **Tattoos** bought in the game that aren't in your default are kept.
- **Relationship**: the story limits or locks it at some points. It's then left alone, with a warning.
- **Saved outfit**: if another outfit is in the same place, it stays.
- **Skin tone**: with another character's face it may not show at first. Load the same save twice.
- **Jason's original body**: if it was never changed, there's nothing to store for that item.
- **Height** can't be changed. The game doesn't keep it in the save.

## Troubleshooting

| Message or symptom | What to do |
|---|---|
| "Abra o Garlic SaveMgr..." | Garlic isn't running. Start it |
| "Já há um save aberto no Garlic." | A save is mounted in Garlic. Unmount it at `http://PS5-IP:8082` |
| "Há um jogo aberto." | Close the game from the PS5 menu |
| "O Garlic ficou ocupado por mais de 3 minutos." | It's probably making an automatic backup. Wait for it to finish |
| "Não achei saves do GTA VI de..." | Check that the right user is active and has a manual save |
| "O jogo salvou de novo..." | The game saved after the panel read the slot. Check the new comparison and repeat |
| "Não consegui entender este save." | A game update may have changed the format. The save wasn't changed. Open an [issue](../../issues) |
| "O painel já está aberto" (on the TV) | JayLu is already running. Open the address shown |
| The page doesn't open | Check the IP, the network, and that the address starts with `http://` |
| The character didn't change | Did you use Continue? Load the slot. For skin only, load it twice |

### Putting a backup back by hand

1. Get the file from `/data/visual-gta/usuarios/ID/backups/`. Its name looks like `SARC0003_2026-12-31_19h22m01`.
2. Rename the copy to the first part only: `SARC0003`.
3. With the game closed, mount the slot with that number in Garlic and replace its `SARC0003` file with yours.
4. Unmount the save.

## Levels and scores

Rockstar doesn't publish these numbers. They come from community analysis and measurements (see the credits).

| Criminal profile | Score | | Relationship | Points |
|---|---|---|---|---|
| Professional | 10 to -10 | | Hot Together (4/4) | 86 to 100 |
| Hardened | -11 to -40 | | Crazy in Love (3/4) | 61 to 85 |
| Violent | -41 to -70 | | Partners in Crime (2/4) | 21 to 60 |
| Psycho | -71 to -100 | | Running on Empty (1/4) | 0 to 20 |

Breaking point and Irredeemable depend on a separate counter, from 0 to 3.

## Files on the console

Everything is in `/data/visual-gta/`: `usuarios/ID/perfil.json` (your default), `usuarios/ID/perfil-anterior.json` (the previous one), `usuarios/ID/backups/` (never deleted automatically), `fotos/` (your pictures) and `registro.txt` (a log).

**To uninstall**, close the panel, remove the payload and delete that folder. Copy any backups you want to keep first.

## Building

You need the [ps5-payload-sdk](https://github.com/ps5-payload-dev/sdk), `make` and Python 3.

```sh
git clone https://github.com/gabriel-bogo/jaylu-attributes-restore
cd jaylu-attributes-restore
export PS5_PAYLOAD_SDK=/opt/ps5-payload-sdk
make          # builds jaylu-attributes-restore_v3.2.elf
make teste    # command line tool to test the core on a computer
```

Issues and pull requests are welcome. **Never attach your save to a public issue.**

## Credits

- **[Save Garage](https://github.com/NotHGM/save-garage)** by NotHGM (GPL v3): level and bar rules, piece tables, body layers, skin tones and names. If this helped you, please [support the original](https://savegarage.dev/support).
- **[Garlic SaveMgr](https://github.com/earthonion/garlic-savemgr)** by earthonion: opens the saves on the console.
- **[GTA-6-Save-decrypt](https://github.com/alfizari/GTA-6-Save-decrypt)** by alfizari: the save file format.
- **[ps5-payload-sdk](https://github.com/ps5-payload-dev/sdk)** by John Törnblom and contributors.
- **[Payload Manager](https://github.com/itsPLK/ps5-payload-manager)** by itsPLK.
- Criminal profile ranges: [v3ry3d](https://www.v3ry3d.com/en-profil-criminel-gta-6.html) and [gta6-honor-editor](https://github.com/noburuboer/gta6-honor-editor) by noburuboer. Relationship ranges: [gta6-relationship-editor](https://github.com/noburuboer/gta6-relationship-editor) by noburuboer.
- **[LZ4](https://github.com/lz4/lz4)** by Yann Collet (BSD 2-Clause, in [LICENSE-LZ4](LICENSE-LZ4)).

## Licence

Based on Save Garage by NotHGM (https://github.com/NotHGM/save-garage)

**This is a modified version that uses parts of Save Garage. It is not the official Save Garage**, and NotHGM does not make, check or support it.

[GNU GPL v3](LICENSE), with Save Garage's additional terms in [NOTICE](NOTICE). Anyone who distributes a version of this project must keep both. No warranty of any kind.

Fan project, not affiliated with Rockstar Games, Take-Two Interactive or Sony. Grand Theft Auto is a trademark of Take-Two Interactive. No game files are included.
