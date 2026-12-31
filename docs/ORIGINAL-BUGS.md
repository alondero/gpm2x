# Mistakes of the original

Each one is in the source that gpm2-decomp proved exact. "Handled" means that the port does the same as the original on purpose, or better; the replacement in `src/port/functions/` says which.

| Function | Mistake | In the port |
|---|---|---|
| `prepare_game_data` | writes into texts of the program | handled: the texts are writable (`CMakeLists.txt`) |
| `find_media_folder` | looks for the CD and its copy protection | handled: replaced |
| `start_game` | wants a screen with 256 colours | handled: replaced |
| 16 functions such as `newest_part` | end without a return value | handled: the replacement returns what the original left in the register |
| 12 functions such as `draw_panel_text` | return nothing, but callers use the result | handled: the same |
| 13 functions such as `race_strength` | read a local before it is set | handled: the replacement sets it and says why to that value |
| `play_wave_file`, `set_speech_path` | look for sounds in `gpm2\wal`, `gpm2\wav` and `gpm2\spchexc` of the CD, so a game without CD had no music and no speech | fixed: the folders `wal`, `wav` and `spchexc` of the game folder |
| `draw_menu` | reads on from the text of the first line into the next ones | handled: `draw_open_menu` joins them |
| `start_new_season` | asks for the driver in seat 3 where it seems to mean seat 0 | kept |
| `rename_options_menu` | changes a menu it never looked up, so nothing happens | kept |
| `race_strength` | uses the number of the car as the seat in `chassis` | kept |
| `reset_game_data` | reads past its table of driver ids | kept: `set_up_unknown_drivers` numbers those drivers again right after it |
| `race_step` | reads and writes past `stop_was_sent` | kept by the layout of the variables |
| `race_step` | outside a race, writes the position of car 39, one behind the last, in every step; that damages the heap, and Windows ends the game in practice, qualifying or warm-up | fixed: `allocate_race` makes room for a spare car, and `write_race_state` leaves it out of saved games |
| `start_season` | reads up to 17 values from a row of 12 in `season_day_shifts` | open: harmless while zeros follow the table |
| pit stops | a refuelling problem shows the text about tyres | kept |
| `cull_packets` | looks for `ACTION_WEATHER` two bytes too early and throws weather packets away | kept |
| `show_link_play_panel` | chooses the second kind of connection for a new player; if there is only one, the host sends empty parts of the saved game for ever | fixed: chooses one that exists |
| `send_staff_change` | three callers leave out its last value, which is sent to the other players | open, matters for network games |
| `add_race_time`, `add_result` | leave 10 bytes of each result row unset, so leftovers from the stack end up in saved games | kept: `tests/game_test.c` leaves these bytes out of its digest |
| `save_or_load` | changes to the drive numbers `drive_before_save` and `drive_before_load`, which nothing ever sets | handled: the replacement changes to a drive only if it is from 1 to 26; the original's C runtime only failed that call, but today's runtime ends the game |
| `write_save_file`, `read_save_file` | copy the path of a set-up into 66 bytes, so one that is longer runs on into the name of the next car | fixed: `keep_setup_name` keeps the name of the file when the path does not fit |
| `copy_car_plans` | copies such a name over itself, which never ends: copying a set-up to another car crashed the game | fixed: copies the 66 bytes of a name |
| `copy_car_plans` | asks whether the mechanics have time for the change, but does not take it from them | kept |
| `setup_change_work` | counts the change of the rear wing where it means the front wing, and counts a smaller angle as time won | kept |
| `ask_save_name`, `ask_open_name` | give the dialog 23 letters of a filter as the place for a path of up to 260 | fixed: a room of its own |
| `finish_test_run` | copies the name of a set-up into 10 bytes, over the lap time and the remarks of the test | fixed: cuts it |
| `finish_test_run` | can write six remarks where four fit, over `was_completed` | kept: the bytes behind it are unused |
| `draw_sponsorship_revenue_panel` | divides by the highest income of the next 16 races, so the game ends when a team without sponsors and merchandise opens it | fixed: shows an empty chart |
