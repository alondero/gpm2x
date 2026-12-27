# The modern career

The base for long careers, new drivers, larger calendars, other numbers of teams and other qualifying formats (issues #8 to #12). It is behind the option `modern_career`, which is off by default.

## Decisions

| Question | Decision | Why |
|---|---|---|
| One switch or many | `modern_career` turns the base on. Each later feature gets an option of its own that needs it. | a player can try one feature without the others |
| How the career is stored | records with members that have a type, a range and a number (`src/modern/model.c`) | one list describes a member for saving, checking, comparing and the network |
| Encoding | an own small binary format | no library to bring along, and it can pass over members that it does not know; MessagePack or CBOR would still need all the checks |
| Saved games of 1996 | read always, written without the option and in network games | the format is the way to and from `GPM2.EXE` |
| Network | a new protocol on the packets of `src/platform/network.c`; one computer decides | the old protocol sends actions of fixed sizes and hopes that all computers come to the same result |
| Players | up to 15 guests in the protocol; the 1996 game stays at 4 players | |
| Security | damaged and forbidden messages are refused; nothing is encrypted | as before: play with people you know |

## What is promised

**With `original=1`, or without `modern_career`**: rules, random numbers, saved games and network are those of 1996. `original=1` does not load modern saves.

**With `modern_career=1`**:

- The 1996 game still plays the career, with the same random numbers. The career beside it only looks (`tests/game_test.c modern`).
- Saved games are modern saves. They keep the ending `.gps`, but `GPM2.EXE` cannot load them.
- A game of 1996 is loaded as always and becomes a modern save when it is saved the next time. To go back, turn the option off, load, and save: the game goes on, and the history that only the career had is lost.
- A network game still uses the network code and the file format of 1996.

## Parts

```
src/modern/bytes    buffers, and reading of data that may be damaged
src/modern/model    the records of a career, checks, digest, changes between two careers
src/modern/random   random numbers, a stream for each part of the game
src/modern/save     modern saves; squeeze.c compresses them
src/modern/session  network games: host and guests, without sockets
src/port/career.c   reads the tables of the 1996 game into the records
```

`src/modern/` knows neither Windows (except for files in `save.c`) nor the game. It is C99 for 32 and 64 bits; `tests/test_modern.py` builds it for the computer itself, with the compiler's checks for memory.

### Who owns what

The 1996 game owns everything that it keeps in its tables. `career.c` copies it at every race announcement, at every save and at the end of a season. The career alone owns what the tables cannot hold: numbers that stay, results of past seasons, the history beyond ten seasons, the random streams, the packs.

A feature that takes a part over (say, the calendar) moves it to the other side: the records own it, and an adapter fills the table for the functions that are not replaced yet. It replaces functions at such a border, not single lines all over the game. When nothing reads the tables any more, the section `ENGN` goes from the saves.

### Records

- Every record has a number that never belongs to another one, even after it is removed. References are these numbers, never places in a table or addresses. 0 is nobody.
- A person stays after retiring. What changes from season to season is in records of its own (`entry`, `standing`, `car`, `account`).
- No table has a fixed size. Do not add one.
- Money is in dollars with 64 bits, times in milliseconds, lengths in metres, texts in UTF-8.
- Each result of the newest 20 finished seasons is kept; older seasons keep calendar and standings. 100 seasons with 24 races and 18 results each take about 120 KB.

### Known gaps in what 1996 can tell

- It does not keep who retired from a race, so only cars with a place have a result.
- For seasons before the option was on, there are only the teams and their drivers at the end of the season, no calendar and no results. If the option is turned on after the last race, that season has results without venues.
- A result gets the team that the driver has when the career first sees it, which is right as long as the option is on.
- Contracts say what is agreed now. Old ones stay as `is_running = 0` with their last values.

## Random numbers

`stream_for(model, "drivers")` gives the stream of a part of the game. It starts from the seed of the career and its name, and its state is saved. More rolls in one part change nothing in another. The seed comes from the first state of the career, so the same start gives the same career. Nothing here calls `rand()`, which belongs to the 1996 game.

## Modern saves

All numbers in the head are little-endian.

| Bytes | |
|---|---|
| 8 | `GPM2X`, CR, LF, 1A |
| 4 | format of the file: 1 |
| 4 | schema of the records: 1 |
| 8 | features that the reader must know, one bit each; bit 0: section `ENGN` |
| 4 | number of sections |
| 20 each | tag of 4 letters, compression (0 none, 1 `squeeze.c`), stored bytes, bytes after unpacking, CRC-32 of the stored bytes |
| 4 | CRC-32 of all of the above |
| | the sections, one after the other |

There is a section for each table, and `ENGN` with the state of the 1996 game (its own file before compression). A table is the next free number, the number of records, and the records in rising order. A record is its number and a block of members: tag × 2 (+ 1 for a text) and the value. Zeros are left out, so the same career always gives the same bytes.

A file is checked completely before the game sees any of it. A new file is written beside the old one and takes its place when it is on the disk; the old one stays as `NAME.gps.bak`.

### Changing the records

| Change | What to do |
|---|---|
| a new member or table | a new tag, and 0 has to mean "not known". Old files load; old programs lose the member |
| a member goes | leave its tag unused for ever |
| old programs would get something wrong | a new bit in the features; they refuse the file and name the reason |
| a member changes its meaning | a new tag. If that is not enough: raise `MODEL_SCHEMA`, and let `decode()` in `save.c` turn the records of each older schema into those of the next one. There is no such step yet |

## Network games

The host owns the career. A message is split into packets of at most 16 KB.

1. A guest sends its protocol, schema, features, a digest of the options that change the rules, its packs in order, its name, and a token if it was there before.
2. The host refuses with a reason (version, rules, the name of the pack, full, closed), or gives a seat and the whole career.
3. A guest sends what its player wants. The host decides, changes its career, and sends the changed records to all, with a number and a digest of the result.
4. A guest whose copy does not have that digest asks for the whole career again.
5. After a lost connection the seat waits. With the token, the guest gets it back and the career of now. Late guests join in the same way.

Pause, speed and "the host saves" are for all.

**Not connected to the game yet.** `session.c` is tested with a network in memory. The pages of the 1996 game still use its own protocol, because its race runs on every computer from fixed tables. Connecting it is work for the first feature that has a race or a season of its own.

## Packs

The career lists what it was played with: the mods in the order of `[mods] folders`, then the game itself. The network compares name, version and digest. Version and digest of a mod are empty until mods have a manifest, which belongs to issue #13. A save that names other mods than those in use still loads.
