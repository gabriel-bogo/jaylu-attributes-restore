# JayLu Attributes Restore

*Versão em português: [README.md](README.md)*

A payload for jailbroken PS5 consoles that **saves and restores Lucia's and Jason's looks and attributes** in GTA VI story mode saves. Set the characters up the way you like, store that as your default, and when the game changes something, put back only what you want from a phone or computer browser. The panel itself is in Portuguese.

Based on Save Garage by NotHGM (https://github.com/NotHGM/save-garage)

**This is a modified version that uses parts of Save Garage. It is not the official Save Garage**, and NotHGM does not make, check or support it.

## What it covers

Relationship, face and skin, body, hair and hair colour, beard (Jason), make-up and nails (Lucia), tattoos, piercings, swimwear, saved outfit (Lucia), strength, stamina, focus, health, melee, weight and criminal profile. Each item is picked on its own, per character.

## Requirements and testing

- A jailbroken PS5 that runs `.elf` payloads, with [Garlic SaveMgr](https://github.com/earthonion/garlic-savemgr) running (port 8082).
- Version 3.1 was used on a PS5 with firmware 14.42 and `PPSA01547` 01.003.001: storing and restoring worked.
- **Version 3.2 (this one) was tested on a computer only**, with copies of real saves and a simulated Garlic. `PPSA38500` and `PPSA29660` are recognised but untested.
- **Keep your own copy of your saves.** Use at your own risk.

## How to use

1. Get the `.elf` from [Releases](../../releases) and send it to the PS5.
2. Close the game and start Garlic SaveMgr, then start JayLu.
3. Open `http://PS5-IP:8095` in a browser on the same network. The panel has no password.
4. First time: choose the slot, tap **Marcar os sem padrão** (select items with no default), then **Guardar** (store). Do the same for the other character.
5. Later: tap **Marcar o que mudou** (select what changed), then **Restaurar** (restore).
6. Load that slot in the game. "Continue" opens the autosave, which JayLu does not touch.

It only sees the active PS5 user's saves, does nothing while a game is open, backs the slot up before writing, reads it back afterwards and puts the original back if anything differs.

## Build

```sh
export PS5_PAYLOAD_SDK=/opt/ps5-payload-sdk
make
```

## Licence and credits

[GNU GPL v3](LICENSE) with Save Garage's additional terms in [NOTICE](NOTICE). Full credits are in the [Portuguese README](README.md#créditos). If this helped you, please [support the original Save Garage](https://savegarage.dev/support).

Fan project, not affiliated with Rockstar Games, Take-Two Interactive or Sony. No game files are included.
