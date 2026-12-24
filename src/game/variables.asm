; Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md.
; The variables of the game that start empty, at their original distance from each other.
.386
.model flat
OPTION CASEMAP:NONE

game_variables SEGMENT PARA PUBLIC 'BSS'
PUBLIC _activate_flag
_activate_flag LABEL BYTE
    DB 4 DUP (?)
PUBLIC _saved_area_old_bitmap
_saved_area_old_bitmap LABEL BYTE
    DB 4 DUP (?)
PUBLIC _saved_area_bitmap
_saved_area_bitmap LABEL BYTE
    DB 8 DUP (?)
PUBLIC _saved_area_dc
_saved_area_dc LABEL BYTE
    DB 8 DUP (?)
PUBLIC _kept_assistants
_kept_assistants LABEL BYTE
    DB 24 DUP (?)
PUBLIC _kept_assistant_salaries
_kept_assistant_salaries LABEL BYTE
    DB 20 DUP (?)
PUBLIC _input_dialog_proc
_input_dialog_proc LABEL BYTE
    DB 4 DUP (?)
    DB 204 DUP (?)
PUBLIC _waiting_player_name_box
_waiting_player_name_box LABEL BYTE
    DB 4 DUP (?)
    DB 24 DUP (?)
PUBLIC _kept_system_colours
_kept_system_colours LABEL BYTE
    DB 76 DUP (?)
PUBLIC _dragged_gear
_dragged_gear LABEL BYTE
    DB 4 DUP (?)
PUBLIC _dragged_gear_ratio
_dragged_gear_ratio LABEL BYTE
    DB 8 DUP (?)
PUBLIC _test_track_dialog_proc
_test_track_dialog_proc LABEL BYTE
    DB 8 DUP (?)
PUBLIC _file_dialog
_file_dialog LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_owner
_file_dialog_owner LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_instance
_file_dialog_instance LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_filter
_file_dialog_filter LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_custom_filter
_file_dialog_custom_filter LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_custom_filter_size
_file_dialog_custom_filter_size LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_filter_index
_file_dialog_filter_index LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_name
_file_dialog_name LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_name_size
_file_dialog_name_size LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_short_name
_file_dialog_short_name LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_short_name_size
_file_dialog_short_name_size LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_folder
_file_dialog_folder LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_title
_file_dialog_title LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_flags
_file_dialog_flags LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_name_offset
_file_dialog_name_offset LABEL BYTE
    DB 2 DUP (?)
PUBLIC _file_dialog_extension_offset
_file_dialog_extension_offset LABEL BYTE
    DB 2 DUP (?)
PUBLIC _file_dialog_extension
_file_dialog_extension LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_custom_data
_file_dialog_custom_data LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_hook
_file_dialog_hook LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_dialog_template
_file_dialog_template LABEL BYTE
    DB 8 DUP (?)
PUBLIC _file_filter_text
_file_filter_text LABEL BYTE
    DB 120 DUP (?)
PUBLIC _chosen_short_name
_chosen_short_name LABEL BYTE
    DB 512 DUP (?)
PUBLIC _edit_dialog_proc
_edit_dialog_proc LABEL BYTE
    DB 4 DUP (?)
    DB 1036 DUP (?)
PUBLIC _new_debug_list
_new_debug_list LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _serial_dialog_kind
_serial_dialog_kind LABEL BYTE
    DB 4 DUP (?)
PUBLIC _message_text
_message_text LABEL BYTE
    DB 16 DUP (?)
PUBLIC _new_chat_edit_box
_new_chat_edit_box LABEL BYTE
    DB 8 DUP (?)
PUBLIC _incoming_packet
_incoming_packet LABEL BYTE
    DB 5 DUP (?)
PUBLIC _incoming_packet_data
_incoming_packet_data LABEL BYTE
    DB 1059 DUP (?)
PUBLIC _message_letter_width
_message_letter_width LABEL BYTE
    DB 8 DUP (?)
PUBLIC _message_text_width
_message_text_width LABEL BYTE
    DB 4 DUP (?)
PUBLIC _dialog_units
_dialog_units LABEL BYTE
    DB 4 DUP (?)
PUBLIC _message_window_old_mode
_message_window_old_mode LABEL BYTE
    DB 4 DUP (?)
PUBLIC _message_window_old_font
_message_window_old_font LABEL BYTE
    DB 4 DUP (?)
PUBLIC _stored_packets
_stored_packets LABEL BYTE
    DB 12704 DUP (?)
PUBLIC _modal_text_left
_modal_text_left LABEL BYTE
    DB 4 DUP (?)
PUBLIC _modal_text_top
_modal_text_top LABEL BYTE
    DB 4 DUP (?)
PUBLIC _modal_text_right
_modal_text_right LABEL BYTE
    DB 4 DUP (?)
PUBLIC _modal_text_bottom
_modal_text_bottom LABEL BYTE
    DB 4 DUP (?)
PUBLIC _message_window_button
_message_window_button LABEL BYTE
    DB 4 DUP (?)
    DB 20 DUP (?)
PUBLIC _message_button_width
_message_button_width LABEL BYTE
    DB 4 DUP (?)
PUBLIC _message_window_dc
_message_window_dc LABEL BYTE
    DB 4 DUP (?)
PUBLIC _notice_dialog_parameter
_notice_dialog_parameter LABEL BYTE
    DB 8 DUP (?)
PUBLIC _outgoing_packet
_outgoing_packet LABEL BYTE
    DB 4 DUP (?)
PUBLIC _outgoing_packet_kind
_outgoing_packet_kind LABEL BYTE
    DB 1028 DUP (?)
PUBLIC _message_window_paint
_message_window_paint LABEL BYTE
    DB 84 DUP (?)
PUBLIC _message_text_height
_message_text_height LABEL BYTE
    DB 4 DUP (?)
PUBLIC _message_letter_height
_message_letter_height LABEL BYTE
    DB 8 DUP (?)
PUBLIC _packet_buffer
_packet_buffer LABEL BYTE
    DB 128 DUP (?)
PUBLIC _new_chat_send_button
_new_chat_send_button LABEL BYTE
    DB 4 DUP (?)
    DB 20 DUP (?)
PUBLIC _message_window_font
_message_window_font LABEL BYTE
    DB 4 DUP (?)
PUBLIC _new_chat_log_list
_new_chat_log_list LABEL BYTE
    DB 4 DUP (?)
PUBLIC _message_window_metrics
_message_window_metrics LABEL BYTE
    DB 56 DUP (?)
PUBLIC _message_first_rectangle
_message_first_rectangle LABEL BYTE
    DB 16 DUP (?)
PUBLIC _message_button
_message_button LABEL BYTE
    DB 16 DUP (?)
    DB 8 DUP (?)
PUBLIC _join_dialog_master_name
_join_dialog_master_name LABEL BYTE
    DB 104 DUP (?)
PUBLIC _join_dialog_name_box
_join_dialog_name_box LABEL BYTE
    DB 4 DUP (?)
PUBLIC _host_dialog_name_box
_host_dialog_name_box LABEL BYTE
    DB 4 DUP (?)
    DB 108 DUP (?)
PUBLIC _connection_window
_connection_window LABEL BYTE
    DB 4 DUP (?)
PUBLIC _host_dialog_name
_host_dialog_name LABEL BYTE
    DB 100 DUP (?)
PUBLIC _master_answered
_master_answered LABEL BYTE
    DB 4 DUP (?)
    DB 100 DUP (?)
PUBLIC _dde_share_window
_dde_share_window LABEL BYTE
    DB 4 DUP (?)
PUBLIC _master_name_length
_master_name_length LABEL BYTE
    DB 4 DUP (?)
PUBLIC _chosen_session_row
_chosen_session_row LABEL BYTE
    DB 4 DUP (?)
PUBLIC _session_list_box
_session_list_box LABEL BYTE
    DB 8 DUP (?)
PUBLIC _direct_play_message
_direct_play_message LABEL BYTE
    DB 4 DUP (?)
    DB 24996 DUP (?)
PUBLIC _game_identifier
_game_identifier LABEL BYTE
    DB 4 DUP (?)
    DB 36 DUP (?)
PUBLIC _chosen_session
_chosen_session LABEL BYTE
    DB 16 DUP (?)
PUBLIC _direct_play_options
_direct_play_options LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _chosen_game_identifier
_chosen_game_identifier LABEL BYTE
    DB 16 DUP (?)
PUBLIC _direct_play_host_left
_direct_play_host_left LABEL BYTE
    DB 4 DUP (?)
PUBLIC _enough_players
_enough_players LABEL BYTE
    DB 4 DUP (?)
PUBLIC _session_details
_session_details LABEL BYTE
    DB 4 DUP (?)
PUBLIC _own_direct_play_player
_own_direct_play_player LABEL BYTE
    DB 4 DUP (?)
PUBLIC _received_machines
_received_machines LABEL BYTE
    DB 280 DUP (?)
PUBLIC _dde_instance_handle
_dde_instance_handle LABEL BYTE
    DB 8 DUP (?)
PUBLIC _dde_queue
_dde_queue LABEL BYTE
    DB 4000 DUP (?)
PUBLIC _game_is_hosted
_game_is_hosted LABEL BYTE
    DB 4 DUP (?)
PUBLIC _dde_teams_data
_dde_teams_data LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _dde_answer_was_empty
_dde_answer_was_empty LABEL BYTE
    DB 4 DUP (?)
PUBLIC _dde_waiting
_dde_waiting LABEL BYTE
    DB 4 DUP (?)
PUBLIC _dde_wait_is_over
_dde_wait_is_over LABEL BYTE
    DB 4 DUP (?)
PUBLIC _master_name_dialog
_master_name_dialog LABEL BYTE
    DB 4 DUP (?)
PUBLIC _join_dialog
_join_dialog LABEL BYTE
    DB 4 DUP (?)
PUBLIC _dde_request
_dde_request LABEL BYTE
    DB 4 DUP (?)
PUBLIC _dde_message_window
_dde_message_window LABEL BYTE
    DB 4 DUP (?)
PUBLIC _here_we_go_data
_here_we_go_data LABEL BYTE
    DB 4 DUP (?)
PUBLIC _difficulty_string
_difficulty_string LABEL BYTE
    DB 4 DUP (?)
PUBLIC _host_dialog_proc
_host_dialog_proc LABEL BYTE
    DB 4 DUP (?)
PUBLIC _dde_queue_place
_dde_queue_place LABEL BYTE
    DB 4 DUP (?)
PUBLIC _slave_leaving_string
_slave_leaving_string LABEL BYTE
    DB 8 DUP (?)
PUBLIC _dde_topic
_dde_topic LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _dde_queue_type
_dde_queue_type LABEL BYTE
    DB 4000 DUP (?)
PUBLIC _team_names_used_string
_team_names_used_string LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _dde_queue_machine
_dde_queue_machine LABEL BYTE
    DB 4000 DUP (?)
PUBLIC _master_name_dialog_proc
_master_name_dialog_proc LABEL BYTE
    DB 4 DUP (?)
PUBLIC _chat_list_window
_chat_list_window LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _master_name_title
_master_name_title LABEL BYTE
    DB 256 DUP (?)
PUBLIC _team_name_string
_team_name_string LABEL BYTE
    DB 16 DUP (?)
PUBLIC _master_computer_name
_master_computer_name LABEL BYTE
    DB 24 DUP (?)
PUBLIC _chat_type_window
_chat_type_window LABEL BYTE
    DB 4 DUP (?)
PUBLIC _network_dde_library
_network_dde_library LABEL BYTE
    DB 4 DUP (?)
PUBLIC _join_dialog_proc
_join_dialog_proc LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _player_ready
_player_ready LABEL BYTE
    DB 64 DUP (?)
PUBLIC _typed_machine_name
_typed_machine_name LABEL BYTE
    DB 128 DUP (?)
PUBLIC _teams_topic
_teams_topic LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _packet_topic_name
_packet_topic_name LABEL BYTE
    DB 4 DUP (?)
    DB 252 DUP (?)
PUBLIC _dde_queue_data
_dde_queue_data LABEL BYTE
    DB 4000 DUP (?)
PUBLIC _freed_team
_freed_team LABEL BYTE
    DB 4 DUP (?)
PUBLIC _network_dde_window
_network_dde_window LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _dde_service_name
_dde_service_name LABEL BYTE
    DB 72 DUP (?)
PUBLIC _dde_queue_length
_dde_queue_length LABEL BYTE
    DB 4 DUP (?)
PUBLIC _own_machine
_own_machine LABEL BYTE
    DB 4 DUP (?)
    DB 40 DUP (?)
PUBLIC _known_machine_count
_known_machine_count LABEL BYTE
    DB 8 DUP (?)
PUBLIC _computer_name
_computer_name LABEL BYTE
    DB 128 DUP (?)
PUBLIC _player_ready_string
_player_ready_string LABEL BYTE
    DB 4 DUP (?)
PUBLIC _joiner_string
_joiner_string LABEL BYTE
    DB 8 DUP (?)
PUBLIC _chosen_team_row
_chosen_team_row LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _master_or_slave_dialog_proc
_master_or_slave_dialog_proc LABEL BYTE
    DB 4 DUP (?)
PUBLIC _dde_dialog_result
_dde_dialog_result LABEL BYTE
    DB 4 DUP (?)
    DB 112 DUP (?)
PUBLIC _packet_topic
_packet_topic LABEL BYTE
    DB 4 DUP (?)
PUBLIC _can_send_string
_can_send_string LABEL BYTE
    DB 4 DUP (?)
PUBLIC _new_machine
_new_machine LABEL BYTE
    DB 4 DUP (?)
PUBLIC _link_machines
_link_machines LABEL BYTE
    DB 280 DUP (?)
    DB 172 DUP (?)
PUBLIC _host_dialog
_host_dialog LABEL BYTE
    DB 4 DUP (?)
PUBLIC _send_list_row
_send_list_row LABEL BYTE
    DB 4 DUP (?)
PUBLIC _test_connection_string
_test_connection_string LABEL BYTE
    DB 4 DUP (?)
PUBLIC _dde_topic_name
_dde_topic_name LABEL BYTE
    DB 256 DUP (?)
PUBLIC _kept_cursor
_kept_cursor LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _dde_queue_size
_dde_queue_size LABEL BYTE
    DB 4000 DUP (?)
PUBLIC _here_we_go_topic
_here_we_go_topic LABEL BYTE
    DB 4 DUP (?)
PUBLIC _prefers_two_cars_page
_prefers_two_cars_page LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _shown_tv_text
_shown_tv_text LABEL BYTE
    DB 100 DUP (?)
PUBLIC _tyre_set_before_stop
_tyre_set_before_stop LABEL BYTE
    DB 4 DUP (?)
PUBLIC _race_list_timer_argument
_race_list_timer_argument LABEL BYTE
    DB 4 DUP (?)
PUBLIC _editor_left_position
_editor_left_position LABEL BYTE
    DB 4 DUP (?)
PUBLIC _car_is_stalled_on_grid
_car_is_stalled_on_grid LABEL BYTE
    DB 12 DUP (?)
PUBLIC _live_results_context
_live_results_context LABEL BYTE
    DB 4 DUP (?)
PUBLIC _pit_stops_context
_pit_stops_context LABEL BYTE
    DB 4 DUP (?)
PUBLIC _pit_stops_seat
_pit_stops_seat LABEL BYTE
    DB 4 DUP (?)
PUBLIC _editor_right_position
_editor_right_position LABEL BYTE
    DB 4 DUP (?)
PUBLIC _pit_stops_team
_pit_stops_team LABEL BYTE
    DB 4 DUP (?)
PUBLIC _race_list_timer_proc
_race_list_timer_proc LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _race_events
_race_events LABEL BYTE
    DB 320 DUP (?)
PUBLIC _race_event_count
_race_event_count LABEL BYTE
    DB 4 DUP (?)
PUBLIC _pit_choices_fixed
_pit_choices_fixed LABEL BYTE
    DB 4 DUP (?)
PUBLIC _race_list_timer_id
_race_list_timer_id LABEL BYTE
    DB 4 DUP (?)
PUBLIC _pit_repair_time
_pit_repair_time LABEL BYTE
    DB 4 DUP (?)
PUBLIC _orders_before
_orders_before LABEL BYTE
    DB 4 DUP (?)
PUBLIC _stalled_grid_car
_stalled_grid_car LABEL BYTE
    DB 4 DUP (?)
PUBLIC _pit_stop_choice
_pit_stop_choice LABEL BYTE
    DB 8 DUP (?)
PUBLIC _notice_stack
_notice_stack LABEL BYTE
    DB 1400 DUP (?)
PUBLIC _notice_stack_count
_notice_stack_count LABEL BYTE
    DB 8 DUP (?)
PUBLIC _link_settings
_link_settings LABEL BYTE
    DB 314 DUP (?)
PUBLIC _has_baton
_has_baton LABEL BYTE
    DB 6 DUP (?)
PUBLIC _sent_file_name
_sent_file_name LABEL BYTE
    DB 200 DUP (?)
PUBLIC _outgoing_data
_outgoing_data LABEL BYTE
    DB 8 DUP (?)
PUBLIC _modal_text
_modal_text LABEL BYTE
    DB 208 DUP (?)
PUBLIC _unread_packet_bytes
_unread_packet_bytes LABEL BYTE
    DB 16 DUP (?)
PUBLIC _outgoing_blocks
_outgoing_blocks LABEL BYTE
    DB 60000 DUP (?)
PUBLIC _packet_source
_packet_source LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_send_is_stored
_file_send_is_stored LABEL BYTE
    DB 4 DUP (?)
PUBLIC _unread_team_panel_flag
_unread_team_panel_flag LABEL BYTE
    DB 8 DUP (?)
PUBLIC _connecting_timer_proc
_connecting_timer_proc LABEL BYTE
    DB 4 DUP (?)
PUBLIC _connecting_timer_id
_connecting_timer_id LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _kept_packets
_kept_packets LABEL BYTE
    DB 256 DUP (?)
PUBLIC _outgoing_transfer
_outgoing_transfer LABEL BYTE
    DB 132 DUP (?)
    DB 12 DUP (?)
PUBLIC _notice_dialog_call
_notice_dialog_call LABEL BYTE
    DB 4 DUP (?)
PUBLIC _notice_window
_notice_window LABEL BYTE
    DB 4 DUP (?)
PUBLIC _notice_was_cancelled
_notice_was_cancelled LABEL BYTE
    DB 4 DUP (?)
PUBLIC _notice_kind
_notice_kind LABEL BYTE
    DB 4 DUP (?)
PUBLIC _notice_shown
_notice_shown LABEL BYTE
    DB 4 DUP (?)
PUBLIC _notice_text
_notice_text LABEL BYTE
    DB 200 DUP (?)
PUBLIC _notice_answer
_notice_answer LABEL BYTE
    DB 4 DUP (?)
PUBLIC _serial_input
_serial_input LABEL BYTE
    DB 1288 DUP (?)
PUBLIC _packet_write_point
_packet_write_point LABEL BYTE
    DB 8 DUP (?)
PUBLIC _player_question
_player_question LABEL BYTE
    DB 28 DUP (?)
PUBLIC _baton_wait_ticks
_baton_wait_ticks LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_send_failures
_file_send_failures LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _sent_file_data
_sent_file_data LABEL BYTE
    DB 4 DUP (?)
PUBLIC _unread_transfer_30
_unread_transfer_30 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _unread_transfer_40
_unread_transfer_40 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _shown_transfer_bytes
_shown_transfer_bytes LABEL BYTE
    DB 4 DUP (?)
PUBLIC _unread_transfer_38
_unread_transfer_38 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _unread_transfer_4c
_unread_transfer_4c LABEL BYTE
    DB 4 DUP (?)
PUBLIC _unread_transfer_size
_unread_transfer_size LABEL BYTE
    DB 4 DUP (?)
PUBLIC _unread_transfer_5a
_unread_transfer_5a LABEL BYTE
    DB 4 DUP (?)
PUBLIC _transfer_was_cancelled
_transfer_was_cancelled LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _input_is_held
_input_is_held LABEL BYTE
    DB 4 DUP (?)
PUBLIC _cursor_before_wait
_cursor_before_wait LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _file_being_sent
_file_being_sent LABEL BYTE
    DB 24 DUP (?)
PUBLIC _sent_file_kind
_sent_file_kind LABEL BYTE
    DB 4 DUP (?)
PUBLIC _sent_file_target
_sent_file_target LABEL BYTE
    DB 4 DUP (?)
PUBLIC _incoming_blocks
_incoming_blocks LABEL BYTE
    DB 60000 DUP (?)
PUBLIC _closing_dialog
_closing_dialog LABEL BYTE
    DB 4 DUP (?)
PUBLIC _closing_dialog_timer
_closing_dialog_timer LABEL BYTE
    DB 4 DUP (?)
PUBLIC _closing_packet_number
_closing_packet_number LABEL BYTE
    DB 8 DUP (?)
PUBLIC _arriving_transfer
_arriving_transfer LABEL BYTE
    DB 132 DUP (?)
    DB 12 DUP (?)
PUBLIC _modal_dialog_proc
_modal_dialog_proc LABEL BYTE
    DB 4 DUP (?)
PUBLIC _modal_dialog_is_open
_modal_dialog_is_open LABEL BYTE
    DB 4 DUP (?)
    DB 216 DUP (?)
PUBLIC _packet_reply
_packet_reply LABEL BYTE
    DB 60020 DUP (?)
PUBLIC _packet_count
_packet_count LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _outgoing_event
_outgoing_event LABEL BYTE
    DB 20 DUP (?)
    DB 12 DUP (?)
PUBLIC _network
_network LABEL BYTE
    DB 64 DUP (?)
PUBLIC _modal_title
_modal_title LABEL BYTE
    DB 200 DUP (?)
PUBLIC _baton_hold_ticks
_baton_hold_ticks LABEL BYTE
    DB 4 DUP (?)
PUBLIC _ticks_without_baton
_ticks_without_baton LABEL BYTE
    DB 4 DUP (?)
PUBLIC _message_window
_message_window LABEL BYTE
    DB 208 DUP (?)
PUBLIC _link_packet
_link_packet LABEL BYTE
    DB 60000 DUP (?)
PUBLIC _link_players
_link_players LABEL BYTE
    DB 136 DUP (?)
    DB 26 DUP (?)
PUBLIC _players_at_announcement
_players_at_announcement LABEL BYTE
    DB 2 DUP (?)
PUBLIC _race_list_owner
_race_list_owner LABEL BYTE
    DB 4 DUP (?)
PUBLIC _loading_link_game
_loading_link_game LABEL BYTE
    DB 4 DUP (?)
PUBLIC _players_leaving
_players_leaving LABEL BYTE
    DB 4 DUP (?)
PUBLIC _player_random_seeds
_player_random_seeds LABEL BYTE
    DB 4 DUP (?)
PUBLIC _shared_random_seed
_shared_random_seed LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _shared_save_kind
_shared_save_kind LABEL BYTE
    DB 4 DUP (?)
PUBLIC _players_connected
_players_connected LABEL BYTE
    DB 4 DUP (?)
PUBLIC _sent_save_kind
_sent_save_kind LABEL BYTE
    DB 4 DUP (?)
PUBLIC _question_data
_question_data LABEL BYTE
    DB 4 DUP (?)
PUBLIC _shared_saves_received
_shared_saves_received LABEL BYTE
    DB 4 DUP (?)
PUBLIC _waiting_for_link_players
_waiting_for_link_players LABEL BYTE
    DB 4 DUP (?)
PUBLIC _players_ready
_players_ready LABEL BYTE
    DB 4 DUP (?)
PUBLIC _setup_is_for_testing
_setup_is_for_testing LABEL BYTE
    DB 4 DUP (?)
PUBLIC _weather_picture_step
_weather_picture_step LABEL BYTE
    DB 4 DUP (?)
PUBLIC _tested_driver
_tested_driver LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _kept_test_car
_kept_test_car LABEL BYTE
    DB 1544 DUP (?)
PUBLIC _testing_car
_testing_car LABEL BYTE
    DB 4 DUP (?)
PUBLIC _test_seat
_test_seat LABEL BYTE
    DB 4 DUP (?)
PUBLIC _test_team
_test_team LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _cycling_colours
_cycling_colours LABEL BYTE
    DB 1024 DUP (?)
PUBLIC _main_framebuffer
_main_framebuffer LABEL BYTE
    DB 4 DUP (?)
PUBLIC _debug_options_proc
_debug_options_proc LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _debug_kinds
_debug_kinds LABEL BYTE
    DB 4 DUP (?)
PUBLIC _debug_filter
_debug_filter LABEL BYTE
    DB 4 DUP (?)
PUBLIC _debug_line_places
_debug_line_places LABEL BYTE
    DB 8 DUP (?)
PUBLIC _debug_window_options
_debug_window_options LABEL BYTE
    DB 4 DUP (?)
PUBLIC _debug_list
_debug_list LABEL BYTE
    DB 4 DUP (?)
PUBLIC _debug_window
_debug_window LABEL BYTE
    DB 4 DUP (?)
PUBLIC _debug_mouse_hook_handle
_debug_mouse_hook_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _debug_mouse_hook_proc
_debug_mouse_hook_proc LABEL BYTE
    DB 4 DUP (?)
PUBLIC _debug_mouse_x
_debug_mouse_x LABEL BYTE
    DB 4 DUP (?)
PUBLIC _debug_mouse_y
_debug_mouse_y LABEL BYTE
    DB 152 DUP (?)
PUBLIC _window_stack
_window_stack LABEL BYTE
    DB 48 DUP (?)
PUBLIC _window_draw_calls
_window_draw_calls LABEL BYTE
    DB 32 DUP (?)
PUBLIC _window_places
_window_places LABEL BYTE
    DB 144 DUP (?)
PUBLIC _windows
_windows LABEL BYTE
    DB 152952 DUP (?)
PUBLIC _course_mark_y
_course_mark_y LABEL BYTE
    DB 8 DUP (?)
PUBLIC _window_stack_dc
_window_stack_dc LABEL BYTE
    DB 48 DUP (?)
PUBLIC _window_stack_framebuffer
_window_stack_framebuffer LABEL BYTE
    DB 48 DUP (?)
PUBLIC _window_stack_saved_screen
_window_stack_saved_screen LABEL BYTE
    DB 48 DUP (?)
PUBLIC _window_stack_handle
_window_stack_handle LABEL BYTE
    DB 40 DUP (?)
PUBLIC _course_mark_drawn
_course_mark_drawn LABEL BYTE
    DB 4 DUP (?)
PUBLIC _last_window_place
_last_window_place LABEL BYTE
    DB 4 DUP (?)
PUBLIC _course_mark_x
_course_mark_x LABEL BYTE
    DB 4 DUP (?)
PUBLIC _window_place_count
_window_place_count LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _main_window_x
_main_window_x LABEL BYTE
    DB 4 DUP (?)
PUBLIC _main_window_y
_main_window_y LABEL BYTE
    DB 4 DUP (?)
PUBLIC _main_window_width
_main_window_width LABEL BYTE
    DB 4 DUP (?)
PUBLIC _main_window_height
_main_window_height LABEL BYTE
    DB 4 DUP (?)
PUBLIC _supplier_kind
_supplier_kind LABEL BYTE
    DB 4 DUP (?)
PUBLIC _fuel_supplier_teams
_fuel_supplier_teams LABEL BYTE
    DB 4 DUP (?)
PUBLIC _credits_countdown
_credits_countdown LABEL BYTE
    DB 4 DUP (?)
PUBLIC _credits_page
_credits_page LABEL BYTE
    DB 4 DUP (?)
PUBLIC _credits_line
_credits_line LABEL BYTE
    DB 4 DUP (?)
PUBLIC _credits_pages
_credits_pages LABEL BYTE
    DB 4 DUP (?)
PUBLIC _title_credits_wait
_title_credits_wait LABEL BYTE
    DB 8 DUP (?)
PUBLIC _credits_page_lines
_credits_page_lines LABEL BYTE
    DB 208 DUP (?)
PUBLIC _credits_page_first
_credits_page_first LABEL BYTE
    DB 200 DUP (?)
PUBLIC _movie_picture
_movie_picture LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_frame_time
_movie_frame_time LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_dc
_movie_dc LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_file
_movie_file LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_script
_movie_script LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_loops
_movie_loops LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_header
_movie_header LABEL BYTE
    DB 136 DUP (?)
PUBLIC _unread_movie_number_1
_unread_movie_number_1 LABEL BYTE
    DB 2 DUP (?)
PUBLIC _unread_movie_number_2
_unread_movie_number_2 LABEL BYTE
    DB 2 DUP (?)
PUBLIC _movie_finished_call
_movie_finished_call LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_pixels
_movie_pixels LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _movie_caption_starts
_movie_caption_starts LABEL BYTE
    DB 20 DUP (?)
PUBLIC _movie_caption_lines
_movie_caption_lines LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_palette_shift
_movie_palette_shift LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_frame
_movie_frame LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_x
_movie_x LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_played_to_end
_movie_played_to_end LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_screen_x
_movie_screen_x LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_flags
_movie_flags LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_bitmap
_movie_bitmap LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_screen_y
_movie_screen_y LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _movie_palette
_movie_palette LABEL BYTE
    DB 1 DUP (?)
PUBLIC _movie_palette_green
_movie_palette_green LABEL BYTE
    DB 1 DUP (?)
PUBLIC _movie_palette_red
_movie_palette_red LABEL BYTE
    DB 1 DUP (?)
PUBLIC _movie_palette_reserved
_movie_palette_reserved LABEL BYTE
    DB 1021 DUP (?)
PUBLIC _movie_width
_movie_width LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_y
_movie_y LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_script_frame
_movie_script_frame LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_last_frame
_movie_last_frame LABEL BYTE
    DB 4 DUP (?)
PUBLIC _movie_caption_text
_movie_caption_text LABEL BYTE
    DB 400 DUP (?)
PUBLIC _movie_caption_ends
_movie_caption_ends LABEL BYTE
    DB 20 DUP (?)
PUBLIC _movie_height
_movie_height LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _movie_caption_colours
_movie_caption_colours LABEL BYTE
    DB 32 DUP (?)
PUBLIC _rolled_teams
_rolled_teams LABEL BYTE
    DB 48 DUP (?)
PUBLIC _roll_row
_roll_row LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _last_grand_prix
_last_grand_prix LABEL BYTE
    DB 20 DUP (?)
PUBLIC _roll_y
_roll_y LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _drivers_by_points
_drivers_by_points LABEL BYTE
    DB 192 DUP (?)
PUBLIC _teams_by_points
_teams_by_points LABEL BYTE
    DB 192 DUP (?)
PUBLIC _news_flash
_news_flash LABEL BYTE
    DB 13924 DUP (?)
PUBLIC _news_flash_finished_call
_news_flash_finished_call LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _latest_news
_latest_news LABEL BYTE
    DB 13924 DUP (?)
    DB 28 DUP (?)
PUBLIC _news_page_stories
_news_page_stories LABEL BYTE
    DB 1 DUP (?)
PUBLIC _news_page_teams
_news_page_teams LABEL BYTE
    DB 1 DUP (?)
PUBLIC _news_page_values
_news_page_values LABEL BYTE
    DB 2 DUP (?)
    DB 172 DUP (?)
PUBLIC _waiting_page_stories
_waiting_page_stories LABEL BYTE
    DB 4 DUP (?)
    DB 172 DUP (?)
PUBLIC _race_news
_race_news LABEL BYTE
    DB 13922 DUP (?)
PUBLIC _news_flash_story
_news_flash_story LABEL BYTE
    DB 2 DUP (?)
PUBLIC _shown_news
_shown_news LABEL BYTE
    DB 4 DUP (?)
PUBLIC _news_flash_amount
_news_flash_amount LABEL BYTE
    DB 8 DUP (?)
PUBLIC _spare_news
_spare_news LABEL BYTE
    DB 13936 DUP (?)
PUBLIC _high_scores
_high_scores LABEL BYTE
    DB 964 DUP (?)
    DB 12 DUP (?)
PUBLIC _mail
_mail LABEL BYTE
    DB 38224 DUP (?)
PUBLIC _mail_count
_mail_count LABEL BYTE
    DB 26 DUP (?)
PUBLIC _advice_number
_advice_number LABEL BYTE
    DB 6 DUP (?)
PUBLIC _text_file_buffer
_text_file_buffer LABEL BYTE
    DB 5000 DUP (?)
PUBLIC _viewed_mail_message
_viewed_mail_message LABEL BYTE
    DB 1 DUP (?)
PUBLIC _viewed_mail_team
_viewed_mail_team LABEL BYTE
    DB 1 DUP (?)
PUBLIC _setup_error_found
_setup_error_found LABEL BYTE
    DB 1 DUP (?)
PUBLIC _advice_was_written
_advice_was_written LABEL BYTE
    DB 1 DUP (?)
PUBLIC _tag_timer_proc
_tag_timer_proc LABEL BYTE
    DB 4 DUP (?)
PUBLIC _tag_player_it
_tag_player_it LABEL BYTE
    DB 4 DUP (?)
PUBLIC _edited_track
_edited_track LABEL BYTE
    DB 1 DUP (?)
PUBLIC _edited_driver
_edited_driver LABEL BYTE
    DB 3 DUP (?)
    DB 8 DUP (?)
PUBLIC _tag_players
_tag_players LABEL BYTE
    DB 48 DUP (?)
PUBLIC _tag_timer_id
_tag_timer_id LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _stand_in_drivers
_stand_in_drivers LABEL BYTE
    DB 4 DUP (?)
    DB 128 DUP (?)
PUBLIC _career_was_lost
_career_was_lost LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _first_team_parts
_first_team_parts LABEL BYTE
    DB 2704 DUP (?)
PUBLIC _raced_track
_raced_track LABEL BYTE
    DB 4 DUP (?)
PUBLIC _players_after_race
_players_after_race LABEL BYTE
    DB 4 DUP (?)
PUBLIC _event_count
_event_count LABEL BYTE
    DB 4 DUP (?)
PUBLIC _players_before_race
_players_before_race LABEL BYTE
    DB 4 DUP (?)
PUBLIC _ended_contracts
_ended_contracts LABEL BYTE
    DB 4 DUP (?)
    DB 128 DUP (?)
PUBLIC _event_index
_event_index LABEL BYTE
    DB 4 DUP (?)
PUBLIC _events_to_run
_events_to_run LABEL BYTE
    DB 8 DUP (?)
PUBLIC _car_was_punished
_car_was_punished LABEL BYTE
    DB 16 DUP (?)
PUBLIC _finished_track
_finished_track LABEL BYTE
    DB 160 DUP (?)
PUBLIC _wealth_groups
_wealth_groups LABEL BYTE
    DB 40 DUP (?)
    DB 8 DUP (?)
PUBLIC _events
_events LABEL BYTE
    DB 3520 DUP (?)
PUBLIC _finished_race
_finished_race LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _wave_format
_wave_format LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _current_music
_current_music LABEL BYTE
    DB 4 DUP (?)
PUBLIC _music_is_paused
_music_is_paused LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _commentary_text
_commentary_text LABEL BYTE
    DB 100 DUP (?)
PUBLIC _speech_failed
_speech_failed LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _speech_file_name
_speech_file_name LABEL BYTE
    DB 252 DUP (?)
PUBLIC _speech_header
_speech_header LABEL BYTE
    DB 4 DUP (?)
PUBLIC _speech_wave
_speech_wave LABEL BYTE
    DB 164000 DUP (?)
PUBLIC _appended_speech
_appended_speech LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _mixer_wave
_mixer_wave LABEL BYTE
    DB 164000 DUP (?)
PUBLIC _sound_result
_sound_result LABEL BYTE
    DB 4 DUP (?)
PUBLIC _speech_length
_speech_length LABEL BYTE
    DB 4 DUP (?)
PUBLIC _wave_device
_wave_device LABEL BYTE
    DB 4 DUP (?)
PUBLIC _sound_is_playing
_sound_is_playing LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _speech_time
_speech_time LABEL BYTE
    DB 4 DUP (?)
PUBLIC _speech_data_length
_speech_data_length LABEL BYTE
    DB 4 DUP (?)
PUBLIC _effect_repeats
_effect_repeats LABEL BYTE
    DB 4 DUP (?)
PUBLIC _music_wait
_music_wait LABEL BYTE
    DB 4 DUP (?)
PUBLIC _restart_sound
_restart_sound LABEL BYTE
    DB 8 DUP (?)
PUBLIC _commentary_has_number
_commentary_has_number LABEL BYTE
    DB 2 DUP (?)
PUBLIC _race_screen
_race_screen LABEL BYTE
    DB 2 DUP (?)
PUBLIC _drive_before_save
_drive_before_save LABEL BYTE
    DB 4 DUP (?)
PUBLIC _packed_run_length
_packed_run_length LABEL BYTE
    DB 4 DUP (?)
PUBLIC _unread_race_flag_5
_unread_race_flag_5 LABEL BYTE
    DB 2 DUP (?)
PUBLIC _race_page_was_shown
_race_page_was_shown LABEL BYTE
    DB 2 DUP (?)
PUBLIC _loaded_file_header
_loaded_file_header LABEL BYTE
    DB 200 DUP (?)
PUBLIC _drive_before_load
_drive_before_load LABEL BYTE
    DB 4 DUP (?)
PUBLIC _loaded_game_is_networked
_loaded_game_is_networked LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_input_buffer
_file_input_buffer LABEL BYTE
    DB 1 DUP (?)
PUBLIC _packed_block
_packed_block LABEL BYTE
    DB 59999 DUP (?)
PUBLIC _file_output_buffer
_file_output_buffer LABEL BYTE
    DB 60000 DUP (?)
PUBLIC _unread_race_number_1
_unread_race_number_1 LABEL BYTE
    DB 16 DUP (?)
PUBLIC _last_lap_times
_last_lap_times LABEL BYTE
    DB 546 DUP (?)
PUBLIC _cars_off_track
_cars_off_track LABEL BYTE
    DB 1 DUP (?)
PUBLIC _unread_race_flag_1
_unread_race_flag_1 LABEL BYTE
    DB 13 DUP (?)
PUBLIC _best_laps
_best_laps LABEL BYTE
    DB 312 DUP (?)
    DB 8 DUP (?)
PUBLIC _driver_message_first
_driver_message_first LABEL BYTE
    DB 39 DUP (?)
PUBLIC _pole_driver
_pole_driver LABEL BYTE
    DB 1 DUP (?)
PUBLIC _cars
_cars LABEL BYTE
    DB 8 DUP (?)
PUBLIC _grid_slots
_grid_slots LABEL BYTE
    DB 320 DUP (?)
PUBLIC _race_team
_race_team LABEL BYTE
    DB 4 DUP (?)
PUBLIC _race_clock_stopped
_race_clock_stopped LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _car_pictures
_car_pictures LABEL BYTE
    DB 53248 DUP (?)
PUBLIC _focus_car
_focus_car LABEL BYTE
    DB 2 DUP (?)
PUBLIC _page_context
_page_context LABEL BYTE
    DB 14 DUP (?)
PUBLIC _kept_car_x
_kept_car_x LABEL BYTE
    DB 1 DUP (?)
PUBLIC _kept_car_y
_kept_car_y LABEL BYTE
    DB 1 DUP (?)
PUBLIC _kept_car_heading
_kept_car_heading LABEL BYTE
    DB 1 DUP (?)
PUBLIC _car_was_in_packet
_car_was_in_packet LABEL BYTE
    DB 153 DUP (?)
PUBLIC _unread_race_number_2
_unread_race_number_2 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _driver_message_shown
_driver_message_shown LABEL BYTE
    DB 39 DUP (?)
PUBLIC _teams_received
_teams_received LABEL BYTE
    DB 1 DUP (?)
PUBLIC _car_ahead
_car_ahead LABEL BYTE
    DB 2 DUP (?)
PUBLIC _roll_length
_roll_length LABEL BYTE
    DB 2 DUP (?)
PUBLIC _follow_colour
_follow_colour LABEL BYTE
    DB 4 DUP (?)
PUBLIC _car_has_stalled
_car_has_stalled LABEL BYTE
    DB 48 DUP (?)
PUBLIC _unread_driver_flags_1
_unread_driver_flags_1 LABEL BYTE
    DB 48 DUP (?)
PUBLIC _driver_messages
_driver_messages LABEL BYTE
    DB 390 DUP (?)
PUBLIC _leader_lap
_leader_lap LABEL BYTE
    DB 2 DUP (?)
PUBLIC _unread_race_number_3
_unread_race_number_3 LABEL BYTE
    DB 2 DUP (?)
PUBLIC _weather_now
_weather_now LABEL BYTE
    DB 2 DUP (?)
PUBLIC _shown_car
_shown_car LABEL BYTE
    DB 4 DUP (?)
PUBLIC _players_on_results
_players_on_results LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _view_follows_focus
_view_follows_focus LABEL BYTE
    DB 2 DUP (?)
PUBLIC _view_car
_view_car LABEL BYTE
    DB 2 DUP (?)
PUBLIC _coverage_follows_focus
_coverage_follows_focus LABEL BYTE
    DB 2 DUP (?)
PUBLIC _focus_choices
_focus_choices LABEL BYTE
    DB 96 DUP (?)
PUBLIC _focus_choice_count
_focus_choice_count LABEL BYTE
    DB 2 DUP (?)
PUBLIC _focus_choice
_focus_choice LABEL BYTE
    DB 2 DUP (?)
PUBLIC _announced_fastest_car
_announced_fastest_car LABEL BYTE
    DB 2 DUP (?)
PUBLIC _lap_record_broken
_lap_record_broken LABEL BYTE
    DB 2 DUP (?)
PUBLIC _race_button_set
_race_button_set LABEL BYTE
    DB 1 DUP (?)
PUBLIC _lap_time_watchers
_lap_time_watchers LABEL BYTE
    DB 8 DUP (?)
PUBLIC _player_focus_cars
_player_focus_cars LABEL BYTE
    DB 41 DUP (?)
PUBLIC _race_message_texts
_race_message_texts LABEL BYTE
    DB 1520 DUP (?)
PUBLIC _lap_positions
_lap_positions LABEL BYTE
    DB 3520 DUP (?)
PUBLIC _car_was_stepped
_car_was_stepped LABEL BYTE
    DB 39 DUP (?)
PUBLIC _unread_race_flag_2
_unread_race_flag_2 LABEL BYTE
    DB 1 DUP (?)
PUBLIC _track_path_points
_track_path_points LABEL BYTE
    DB 2 DUP (?)
PUBLIC _running_seat
_running_seat LABEL BYTE
    DB 2 DUP (?)
PUBLIC _first_finisher
_first_finisher LABEL BYTE
    DB 4 DUP (?)
PUBLIC _car_incident
_car_incident LABEL BYTE
    DB 40 DUP (?)
PUBLIC _shown_tv_event
_shown_tv_event LABEL BYTE
    DB 8 DUP (?)
PUBLIC _track_map_pixels
_track_map_pixels LABEL BYTE
    DB 40000 DUP (?)
PUBLIC _tv_report
_tv_report LABEL BYTE
    DB 1 DUP (?)
PUBLIC _tv_queue_block
_tv_queue_block LABEL BYTE
    DB 1 DUP (?)
PUBLIC _running_team
_running_team LABEL BYTE
    DB 14 DUP (?)
PUBLIC _pit_queue
_pit_queue LABEL BYTE
    DB 40 DUP (?)
PUBLIC _race_buttons_held
_race_buttons_held LABEL BYTE
    DB 8 DUP (?)
PUBLIC _zone_colours
_zone_colours LABEL BYTE
    DB 300 DUP (?)
PUBLIC _next_commentary_place
_next_commentary_place LABEL BYTE
    DB 4 DUP (?)
PUBLIC _session_was_begun_early
_session_was_begun_early LABEL BYTE
    DB 16 DUP (?)
PUBLIC _race_times
_race_times LABEL BYTE
    DB 548 DUP (?)
PUBLIC _session_over_ticks
_session_over_ticks LABEL BYTE
    DB 12 DUP (?)
PUBLIC _cars_by_laps
_cars_by_laps LABEL BYTE
    DB 78 DUP (?)
PUBLIC _car_speeds_shown
_car_speeds_shown LABEL BYTE
    DB 2 DUP (?)
PUBLIC _unread_race_number_4
_unread_race_number_4 LABEL BYTE
    DB 16 DUP (?)
PUBLIC _transport_plans
_transport_plans LABEL BYTE
    DB 182 DUP (?)
PUBLIC _ticks_between_cars
_ticks_between_cars LABEL BYTE
    DB 10 DUP (?)
PUBLIC _pit_is_busy
_pit_is_busy LABEL BYTE
    DB 16 DUP (?)
PUBLIC _team_transport
_team_transport LABEL BYTE
    DB 1372 DUP (?)
PUBLIC _ticks_to_next_car
_ticks_to_next_car LABEL BYTE
    DB 4 DUP (?)
PUBLIC _teams_to_run
_teams_to_run LABEL BYTE
    DB 16 DUP (?)
PUBLIC _unread_driver_flags_2
_unread_driver_flags_2 LABEL BYTE
    DB 40 DUP (?)
PUBLIC _qualifying_is_over
_qualifying_is_over LABEL BYTE
    DB 8 DUP (?)
PUBLIC _car_incident_was_reported
_car_incident_was_reported LABEL BYTE
    DB 40 DUP (?)
PUBLIC _pit_board_minutes
_pit_board_minutes LABEL BYTE
    DB 8 DUP (?)
PUBLIC _race_button_pictures
_race_button_pictures LABEL BYTE
    DB 62840 DUP (?)
PUBLIC _scrutineer_picture_shown
_scrutineer_picture_shown LABEL BYTE
    DB 4 DUP (?)
PUBLIC _start_lights_lit
_start_lights_lit LABEL BYTE
    DB 4 DUP (?)
PUBLIC _race_speed
_race_speed LABEL BYTE
    DB 16 DUP (?)
PUBLIC _driver_incidents
_driver_incidents LABEL BYTE
    DB 39 DUP (?)
PUBLIC _grid_is_set
_grid_is_set LABEL BYTE
    DB 1 DUP (?)
PUBLIC _track_write_start
_track_write_start LABEL BYTE
    DB 8 DUP (?)
PUBLIC _car_out_text
_car_out_text LABEL BYTE
    DB 200 DUP (?)
PUBLIC _track_step_length
_track_step_length LABEL BYTE
    DB 2 DUP (?)
PUBLIC _first_running_team
_first_running_team LABEL BYTE
    DB 6 DUP (?)
PUBLIC _car_crash_pictures
_car_crash_pictures LABEL BYTE
    DB 6760 DUP (?)
PUBLIC _start_line_width
_start_line_width LABEL BYTE
    DB 8 DUP (?)
PUBLIC _race_time_at_lap
_race_time_at_lap LABEL BYTE
    DB 42120 DUP (?)
PUBLIC _going_to_race
_going_to_race LABEL BYTE
    DB 8 DUP (?)
PUBLIC _session_track
_session_track LABEL BYTE
    DB 148 DUP (?)
PUBLIC _circuit_choice_from_setup
_circuit_choice_from_setup LABEL BYTE
    DB 4 DUP (?)
PUBLIC _race_buttons_need_draw
_race_buttons_need_draw LABEL BYTE
    DB 4 DUP (?)
PUBLIC _teams_to_run_count
_teams_to_run_count LABEL BYTE
    DB 4 DUP (?)
PUBLIC _track_write_point
_track_write_point LABEL BYTE
    DB 4 DUP (?)
PUBLIC _player_at_announcement
_player_at_announcement LABEL BYTE
    DB 12 DUP (?)
PUBLIC _said_past_half_distance
_said_past_half_distance LABEL BYTE
    DB 1 DUP (?)
PUBLIC _said_near_half_distance
_said_near_half_distance LABEL BYTE
    DB 1 DUP (?)
PUBLIC _said_last_lap
_said_last_lap LABEL BYTE
    DB 1 DUP (?)
PUBLIC _said_cars_left
_said_cars_left LABEL BYTE
    DB 1 DUP (?)
PUBLIC _said_quarter_distance
_said_quarter_distance LABEL BYTE
    DB 1 DUP (?)
PUBLIC _said_early_laps
_said_early_laps LABEL BYTE
    DB 1 DUP (?)
PUBLIC _said_formation_first
_said_formation_first LABEL BYTE
    DB 1 DUP (?)
PUBLIC _said_formation_second
_said_formation_second LABEL BYTE
    DB 1 DUP (?)
PUBLIC _said_formation_driver
_said_formation_driver LABEL BYTE
    DB 1 DUP (?)
PUBLIC _said_formation_lap
_said_formation_lap LABEL BYTE
    DB 1 DUP (?)
PUBLIC _said_qualifying_opening
_said_qualifying_opening LABEL BYTE
    DB 1 DUP (?)
PUBLIC _qualifying_places_read
_qualifying_places_read LABEL BYTE
    DB 1 DUP (?)
PUBLIC _places_commentary_step
_places_commentary_step LABEL BYTE
    DB 1 DUP (?)
PUBLIC _race_opening_said
_race_opening_said LABEL BYTE
    DB 3 DUP (?)
    DB 48 DUP (?)
PUBLIC _car_order
_car_order LABEL BYTE
    DB 78 DUP (?)
PUBLIC _cars_finished
_cars_finished LABEL BYTE
    DB 2 DUP (?)
PUBLIC _test_track
_test_track LABEL BYTE
    DB 2 DUP (?)
PUBLIC _laps_to_run
_laps_to_run LABEL BYTE
    DB 2 DUP (?)
PUBLIC _baton_idle_steps
_baton_idle_steps LABEL BYTE
    DB 4 DUP (?)
PUBLIC _split_point_1
_split_point_1 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _split_point_2
_split_point_2 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _weather_steps
_weather_steps LABEL BYTE
    DB 1 DUP (?)
PUBLIC _unread_race_flag_3
_unread_race_flag_3 LABEL BYTE
    DB 1 DUP (?)
PUBLIC _grid_from_file
_grid_from_file LABEL BYTE
    DB 2 DUP (?)
PUBLIC _helicopter_view_on
_helicopter_view_on LABEL BYTE
    DB 2 DUP (?)
PUBLIC _teams_run
_teams_run LABEL BYTE
    DB 2 DUP (?)
PUBLIC _car_setup_kept
_car_setup_kept LABEL BYTE
    DB 2 DUP (?)
PUBLIC _car_count
_car_count LABEL BYTE
    DB 2 DUP (?)
PUBLIC _pit_board_seconds
_pit_board_seconds LABEL BYTE
    DB 4 DUP (?)
PUBLIC _cars_out
_cars_out LABEL BYTE
    DB 312 DUP (?)
PUBLIC _car_out_count
_car_out_count LABEL BYTE
    DB 4 DUP (?)
PUBLIC _car_out_shown
_car_out_shown LABEL BYTE
    DB 4 DUP (?)
PUBLIC _unread_race_number_5
_unread_race_number_5 LABEL BYTE
    DB 2 DUP (?)
PUBLIC _picking_car_on_track
_picking_car_on_track LABEL BYTE
    DB 2 DUP (?)
PUBLIC _track_points
_track_points LABEL BYTE
    DB 2 DUP (?)
PUBLIC _target_weather
_target_weather LABEL BYTE
    DB 2 DUP (?)
PUBLIC _race_clock_needs_start
_race_clock_needs_start LABEL BYTE
    DB 4 DUP (?)
PUBLIC _race_ticks
_race_ticks LABEL BYTE
    DB 4 DUP (?)
PUBLIC _tv_coverage_teams
_tv_coverage_teams LABEL BYTE
    DB 12 DUP (?)
PUBLIC _default_car_data
_default_car_data LABEL BYTE
    DB 4 DUP (?)
PUBLIC _weather_interval
_weather_interval LABEL BYTE
    DB 16 DUP (?)
PUBLIC _test_results
_test_results LABEL BYTE
    DB 40 DUP (?)
PUBLIC _pit_board_fraction
_pit_board_fraction LABEL BYTE
    DB 2 DUP (?)
PUBLIC _race_view_on
_race_view_on LABEL BYTE
    DB 2 DUP (?)
PUBLIC _fastest_lap_hundredths
_fastest_lap_hundredths LABEL BYTE
    DB 4 DUP (?)
PUBLIC _flag_picture
_flag_picture LABEL BYTE
    DB 2048 DUP (?)
PUBLIC _unread_driver_flags_3
_unread_driver_flags_3 LABEL BYTE
    DB 39 DUP (?)
PUBLIC _session_type
_session_type LABEL BYTE
    DB 9 DUP (?)
PUBLIC _race_results
_race_results LABEL BYTE
    DB 546 DUP (?)
PUBLIC _unread_race_flag_4
_unread_race_flag_4 LABEL BYTE
    DB 2 DUP (?)
    DB 12 DUP (?)
PUBLIC _announced_weather
_announced_weather LABEL BYTE
    DB 48 DUP (?)
PUBLIC _tv_events
_tv_events LABEL BYTE
    DB 1600 DUP (?)
PUBLIC _coverage_flags
_coverage_flags LABEL BYTE
    DB 39 DUP (?)
PUBLIC _unread_race_flag_6
_unread_race_flag_6 LABEL BYTE
    DB 1 DUP (?)
PUBLIC _race_flags
_race_flags LABEL BYTE
    DB 4 DUP (?)
PUBLIC _coverage_queue_length
_coverage_queue_length LABEL BYTE
    DB 4 DUP (?)
PUBLIC _driver_message_next
_driver_message_next LABEL BYTE
    DB 40 DUP (?)
PUBLIC _allocated_track_picture
_allocated_track_picture LABEL BYTE
    DB 4 DUP (?)
PUBLIC _allocated_cars
_allocated_cars LABEL BYTE
    DB 4 DUP (?)
PUBLIC _lap_times
_lap_times LABEL BYTE
    DB 42120 DUP (?)
    DB 8 DUP (?)
PUBLIC _unread_driver_flags_4
_unread_driver_flags_4 LABEL BYTE
    DB 48 DUP (?)
PUBLIC _track_path
_track_path LABEL BYTE
    DB 2 DUP (?)
PUBLIC _track_path_y
_track_path_y LABEL BYTE
    DB 19998 DUP (?)
PUBLIC _track_picture
_track_picture LABEL BYTE
    DB 4 DUP (?)
PUBLIC _go_to_race_timer_number
_go_to_race_timer_number LABEL BYTE
    DB 4 DUP (?)
PUBLIC _pit_repair_changed
_pit_repair_changed LABEL BYTE
    DB 4 DUP (?)
PUBLIC _cars_on_track
_cars_on_track LABEL BYTE
    DB 2 DUP (?)
PUBLIC _race_step_count
_race_step_count LABEL BYTE
    DB 2 DUP (?)
PUBLIC _running_cars
_running_cars LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _unread_race_table
_unread_race_table LABEL BYTE
    DB 390 DUP (?)
PUBLIC _grid_page_was_shown
_grid_page_was_shown LABEL BYTE
    DB 10 DUP (?)
PUBLIC _shown_cars
_shown_cars LABEL BYTE
    DB 6 DUP (?)
PUBLIC _two_cars_view_on
_two_cars_view_on LABEL BYTE
    DB 2 DUP (?)
PUBLIC _two_cars_first_place
_two_cars_first_place LABEL BYTE
    DB 2 DUP (?)
PUBLIC _two_cars_row_cars
_two_cars_row_cars LABEL BYTE
    DB 78 DUP (?)
PUBLIC _two_cars_message_until
_two_cars_message_until LABEL BYTE
    DB 4 DUP (?)
PUBLIC _two_cars_message_count
_two_cars_message_count LABEL BYTE
    DB 2 DUP (?)
PUBLIC _two_cars_messages
_two_cars_messages LABEL BYTE
    DB 202 DUP (?)
    DB 8 DUP (?)
PUBLIC _unread_driver_flags_5
_unread_driver_flags_5 LABEL BYTE
    DB 40 DUP (?)
PUBLIC _kept_ticks_between_cars
_kept_ticks_between_cars LABEL BYTE
    DB 2 DUP (?)
PUBLIC _race_page_open
_race_page_open LABEL BYTE
    DB 1 DUP (?)
PUBLIC _session_started
_session_started LABEL BYTE
    DB 1 DUP (?)
PUBLIC _race_seat
_race_seat LABEL BYTE
    DB 4 DUP (?)
PUBLIC _shown_grid_slots
_shown_grid_slots LABEL BYTE
    DB 156 DUP (?)
PUBLIC _pit_queue_count
_pit_queue_count LABEL BYTE
    DB 4 DUP (?)
PUBLIC _time_per_point
_time_per_point LABEL BYTE
    DB 4 DUP (?)
PUBLIC _race_message_shown
_race_message_shown LABEL BYTE
    DB 12 DUP (?)
PUBLIC _last_driver_message
_last_driver_message LABEL BYTE
    DB 39 DUP (?)
PUBLIC _offered_sponsor
_offered_sponsor LABEL BYTE
    DB 1 DUP (?)
PUBLIC _deal_amount
_deal_amount LABEL BYTE
    DB 8 DUP (?)
PUBLIC _offer_races
_offer_races LABEL BYTE
    DB 16 DUP (?)
PUBLIC _zone_class_is_open
_zone_class_is_open LABEL BYTE
    DB 5 DUP (?)
PUBLIC _chosen_offer
_chosen_offer LABEL BYTE
    DB 11 DUP (?)
PUBLIC _offer_sponsors
_offer_sponsors LABEL BYTE
    DB 12 DUP (?)
PUBLIC _sponsors_time_opened
_sponsors_time_opened LABEL BYTE
    DB 4 DUP (?)
PUBLIC _offer_amounts
_offer_amounts LABEL BYTE
    DB 48 DUP (?)
PUBLIC _sponsor_zone_picture
_sponsor_zone_picture LABEL BYTE
    DB 4 DUP (?)
    DB 9996 DUP (?)
PUBLIC _goods_wanted
_goods_wanted LABEL BYTE
    DB 20 DUP (?)
PUBLIC _deal_races
_deal_races LABEL BYTE
    DB 1 DUP (?)
PUBLIC _offered_zone
_offered_zone LABEL BYTE
    DB 1 DUP (?)
PUBLIC _seller_has_refused
_seller_has_refused LABEL BYTE
    DB 2 DUP (?)
PUBLIC _insurance_before
_insurance_before LABEL BYTE
    DB 1 DUP (?)
PUBLIC _insurance_before_2
_insurance_before_2 LABEL BYTE
    DB 1 DUP (?)
PUBLIC _insurance_before_3
_insurance_before_3 LABEL BYTE
    DB 2 DUP (?)
PUBLIC _text_field
_text_field LABEL BYTE
    DB 52 DUP (?)
PUBLIC _text_field_text
_text_field_text LABEL BYTE
    DB 52 DUP (?)
PUBLIC _reported_car
_reported_car LABEL BYTE
    DB 4 DUP (?)
PUBLIC _staff_time_line
_staff_time_line LABEL BYTE
    DB 4 DUP (?)
PUBLIC _kept_choice
_kept_choice LABEL BYTE
    DB 4 DUP (?)
PUBLIC _wind_tunnel_target_drop
_wind_tunnel_target_drop LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _slider_pictures
_slider_pictures LABEL BYTE
    DB 480 DUP (?)
PUBLIC _tunnel_points
_tunnel_points LABEL BYTE
    DB 2 DUP (?)
PUBLIC _tunnel_points_y
_tunnel_points_y LABEL BYTE
    DB 2398 DUP (?)
PUBLIC _ballast_marker_y
_ballast_marker_y LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _seat_page_drivers
_seat_page_drivers LABEL BYTE
    DB 12 DUP (?)
PUBLIC _wind_tunnel_corner_speed
_wind_tunnel_corner_speed LABEL BYTE
    DB 4 DUP (?)
PUBLIC _wind_tunnel_straight_speed
_wind_tunnel_straight_speed LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _corner_speeds
_corner_speeds LABEL BYTE
    DB 504 DUP (?)
PUBLIC _first_listed_component
_first_listed_component LABEL BYTE
    DB 4 DUP (?)
PUBLIC _brake_marker_x
_brake_marker_x LABEL BYTE
    DB 4 DUP (?)
PUBLIC _report_from_design
_report_from_design LABEL BYTE
    DB 2 DUP (?)
PUBLIC _tunnel_last_point
_tunnel_last_point LABEL BYTE
    DB 2 DUP (?)
PUBLIC _listed_components
_listed_components LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _course
_course LABEL BYTE
    DB 63038 DUP (?)
PUBLIC _tunnel_point_count
_tunnel_point_count LABEL BYTE
    DB 2 DUP (?)
PUBLIC _straight_speeds
_straight_speeds LABEL BYTE
    DB 504 DUP (?)
PUBLIC _tunnel_opened_from_setup
_tunnel_opened_from_setup LABEL BYTE
    DB 1 DUP (?)
PUBLIC _wind_tunnel_ticks
_wind_tunnel_ticks LABEL BYTE
    DB 1 DUP (?)
PUBLIC _acquire_kind
_acquire_kind LABEL BYTE
    DB 2 DUP (?)
PUBLIC _wind_tunnel_state
_wind_tunnel_state LABEL BYTE
    DB 4 DUP (?)
PUBLIC _marked_part
_marked_part LABEL BYTE
    DB 4 DUP (?)
PUBLIC _tunnel_point
_tunnel_point LABEL BYTE
    DB 2 DUP (?)
PUBLIC _wind_tunnel_was_used
_wind_tunnel_was_used LABEL BYTE
    DB 2 DUP (?)
PUBLIC _horsepower_range
_horsepower_range LABEL BYTE
    DB 4 DUP (?)
PUBLIC _lowest_engine_weight
_lowest_engine_weight LABEL BYTE
    DB 4 DUP (?)
PUBLIC _engine_weight_range
_engine_weight_range LABEL BYTE
    DB 4 DUP (?)
PUBLIC _lowest_horsepower
_lowest_horsepower LABEL BYTE
    DB 4 DUP (?)
PUBLIC _last_icon
_last_icon LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_right_click
_page_right_click LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_flags
_page_flags LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_has_icon_bar
_page_has_icon_bar LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_width
_page_width LABEL BYTE
    DB 8 DUP (?)
PUBLIC _page_text
_page_text LABEL BYTE
    DB 50 DUP (?)
PUBLIC _unread_developer_flag
_unread_developer_flag LABEL BYTE
    DB 2 DUP (?)
    DB 9452 DUP (?)
PUBLIC _kept_page_data
_kept_page_data LABEL BYTE
    DB 4 DUP (?)
    DB 48 DUP (?)
PUBLIC _icon_label_x
_icon_label_x LABEL BYTE
    DB 4 DUP (?)
PUBLIC _icon_label_y
_icon_label_y LABEL BYTE
    DB 4 DUP (?)
PUBLIC _toolbar_pictures
_toolbar_pictures LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_controls
_page_controls LABEL BYTE
    DB 12160 DUP (?)
PUBLIC _page_height
_page_height LABEL BYTE
    DB 4 DUP (?)
PUBLIC _icon_at_mouse
_icon_at_mouse LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _page_draw
_page_draw LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_handler
_page_handler LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_key_handler
_page_key_handler LABEL BYTE
    DB 4 DUP (?)
PUBLIC _icon_label
_icon_label LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_x
_page_x LABEL BYTE
    DB 4 DUP (?)
PUBLIC _focused_control
_focused_control LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_y
_page_y LABEL BYTE
    DB 8 DUP (?)
PUBLIC _red_button_pictures
_red_button_pictures LABEL BYTE
    DB 4 DUP (?)
    DB 5276 DUP (?)
PUBLIC _page_event
_page_event LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _message_box_window
_message_box_window LABEL BYTE
    DB 4 DUP (?)
PUBLIC _message_box_proc
_message_box_proc LABEL BYTE
    DB 4 DUP (?)
PUBLIC _old_message_box_proc
_old_message_box_proc LABEL BYTE
    DB 4 DUP (?)
PUBLIC _chosen_circuit
_chosen_circuit LABEL BYTE
    DB 1 DUP (?)
PUBLIC _chosen_country
_chosen_country LABEL BYTE
    DB 3 DUP (?)
PUBLIC _link_service_count
_link_service_count LABEL BYTE
    DB 4 DUP (?)
PUBLIC _difficulty_panel_kind
_difficulty_panel_kind LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _edited_calendar
_edited_calendar LABEL BYTE
    DB 64 DUP (?)
PUBLIC _chosen_value
_chosen_value LABEL BYTE
    DB 4 DUP (?)
PUBLIC _team_to_play_kind
_team_to_play_kind LABEL BYTE
    DB 4 DUP (?)
PUBLIC _currency_symbol
_currency_symbol LABEL BYTE
    DB 1 DUP (?)
PUBLIC _new_game_is_open
_new_game_is_open LABEL BYTE
    DB 3 DUP (?)
PUBLIC _toolbar_menu_first_picture
_toolbar_menu_first_picture LABEL BYTE
    DB 4 DUP (?)
PUBLIC _toolbar_menu_width
_toolbar_menu_width LABEL BYTE
    DB 4 DUP (?)
PUBLIC _toolbar_menu_control
_toolbar_menu_control LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _toolbar_menu_pictures
_toolbar_menu_pictures LABEL BYTE
    DB 4 DUP (?)
    DB 21500 DUP (?)
PUBLIC _panel_title_height
_panel_title_height LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _driver_name_before
_driver_name_before LABEL BYTE
    DB 20 DUP (?)
PUBLIC _currency_glyph
_currency_glyph LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _kept_button_x
_kept_button_x LABEL BYTE
    DB 2 DUP (?)
PUBLIC _kept_button_y
_kept_button_y LABEL BYTE
    DB 46 DUP (?)
PUBLIC _drop_down_was_pressed
_drop_down_was_pressed LABEL BYTE
    DB 4 DUP (?)
PUBLIC _link_teams_dialog_handle
_link_teams_dialog_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _team_to_select
_team_to_select LABEL BYTE
    DB 4 DUP (?)
PUBLIC _menu_chosen_call
_menu_chosen_call LABEL BYTE
    DB 4 DUP (?)
PUBLIC _link_dialog
_link_dialog LABEL BYTE
    DB 4 DUP (?)
PUBLIC _test_movie_team
_test_movie_team LABEL BYTE
    DB 4 DUP (?)
PUBLIC _chosen_engine
_chosen_engine LABEL BYTE
    DB 4 DUP (?)
PUBLIC _test_movie_palette
_test_movie_palette LABEL BYTE
    DB 1 DUP (?)
PUBLIC _drop_down_is_from_icon
_drop_down_is_from_icon LABEL BYTE
    DB 3 DUP (?)
PUBLIC _link_service_ids
_link_service_ids LABEL BYTE
    DB 40 DUP (?)
PUBLIC _toolbar_menu_was_pressed
_toolbar_menu_was_pressed LABEL BYTE
    DB 4 DUP (?)
PUBLIC _calendar_race
_calendar_race LABEL BYTE
    DB 4 DUP (?)
PUBLIC _minutes_used
_minutes_used LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _main_picture_file_before
_main_picture_file_before LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _contract_person_name
_contract_person_name LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _link_team_player
_link_team_player LABEL BYTE
    DB 14 DUP (?)
PUBLIC _menu_row
_menu_row LABEL BYTE
    DB 2 DUP (?)
PUBLIC _own_link_team
_own_link_team LABEL BYTE
    DB 4 DUP (?)
PUBLIC _menu_left
_menu_left LABEL BYTE
    DB 2 DUP (?)
PUBLIC _menu_top
_menu_top LABEL BYTE
    DB 2 DUP (?)
PUBLIC _toolbar_menu_was_entered
_toolbar_menu_was_entered LABEL BYTE
    DB 4 DUP (?)
PUBLIC _difficulty_choice
_difficulty_choice LABEL BYTE
    DB 4 DUP (?)
PUBLIC _kept_drop_down_control
_kept_drop_down_control LABEL BYTE
    DB 4 DUP (?)
    DB 60 DUP (?)
PUBLIC _drop_down_menu
_drop_down_menu LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_choice_1
_page_choice_1 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_choice_2
_page_choice_2 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_choice_3
_page_choice_3 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _chosen_nationality
_chosen_nationality LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _link_service_names
_link_service_names LABEL BYTE
    DB 500 DUP (?)
PUBLIC _chosen_link_team
_chosen_link_team LABEL BYTE
    DB 4 DUP (?)
PUBLIC _nationality_before
_nationality_before LABEL BYTE
    DB 8 DUP (?)
PUBLIC _race_finishers
_race_finishers LABEL BYTE
    DB 784 DUP (?)
PUBLIC _sponsor_money_share
_sponsor_money_share LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _rules
_rules LABEL BYTE
    DB 4 DUP (?)
PUBLIC _DAT_0069ced4
_DAT_0069ced4 LABEL BYTE
    DB 19 DUP (?)
PUBLIC _DAT_0069cee7
_DAT_0069cee7 LABEL BYTE
    DB 21 DUP (?)
PUBLIC _DAT_0069cefc
_DAT_0069cefc LABEL BYTE
    DB 2 DUP (?)
PUBLIC _DAT_0069cefe
_DAT_0069cefe LABEL BYTE
    DB 10 DUP (?)
PUBLIC _DAT_0069cf08
_DAT_0069cf08 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _DAT_0069cf0c
_DAT_0069cf0c LABEL BYTE
    DB 2 DUP (?)
PUBLIC _DAT_0069cf0e
_DAT_0069cf0e LABEL BYTE
    DB 34 DUP (?)
PUBLIC _fastest_pit_times
_fastest_pit_times LABEL BYTE
    DB 784 DUP (?)
PUBLIC _commercial_managers
_commercial_managers LABEL BYTE
    DB 2576 DUP (?)
PUBLIC _mechanic_names
_mechanic_names LABEL BYTE
    DB 672 DUP (?)
PUBLIC _engines
_engines LABEL BYTE
    DB 512 DUP (?)
PUBLIC _team_names
_team_names LABEL BYTE
    DB 288 DUP (?)
PUBLIC _original_driver_names
_original_driver_names LABEL BYTE
    DB 4 DUP (?)
    DB 1660 DUP (?)
PUBLIC _engine_names
_engine_names LABEL BYTE
    DB 320 DUP (?)
PUBLIC _original_team_names
_original_team_names LABEL BYTE
    DB 4 DUP (?)
    DB 284 DUP (?)
PUBLIC _money_text_buffer
_money_text_buffer LABEL BYTE
    DB 32 DUP (?)
PUBLIC _money_text_buffer_2
_money_text_buffer_2 LABEL BYTE
    DB 20 DUP (?)
PUBLIC _race_index
_race_index LABEL BYTE
    DB 12 DUP (?)
PUBLIC _teams
_teams LABEL BYTE
    DB 55560 DUP (?)
    DB 8 DUP (?)
PUBLIC _current_track
_current_track LABEL BYTE
    DB 148 DUP (?)
    DB 12 DUP (?)
PUBLIC _engineers
_engineers LABEL BYTE
    DB 2512 DUP (?)
PUBLIC _engineer_names
_engineer_names LABEL BYTE
    DB 672 DUP (?)
PUBLIC _mechanics
_mechanics LABEL BYTE
    DB 2508 DUP (?)
PUBLIC _invented_name_number
_invented_name_number LABEL BYTE
    DB 2 DUP (?)
PUBLIC _season_number
_season_number LABEL BYTE
    DB 2 DUP (?)
PUBLIC _drivers
_drivers LABEL BYTE
    DB 13572 DUP (?)
    DB 188 DUP (?)
PUBLIC _designer_names
_designer_names LABEL BYTE
    DB 672 DUP (?)
PUBLIC _original_engineer_names
_original_engineer_names LABEL BYTE
    DB 4 DUP (?)
    DB 668 DUP (?)
PUBLIC _driver_names
_driver_names LABEL BYTE
    DB 1664 DUP (?)
PUBLIC _qualifying_times
_qualifying_times LABEL BYTE
    DB 784 DUP (?)
PUBLIC _original_mechanic_names
_original_mechanic_names LABEL BYTE
    DB 4 DUP (?)
    DB 668 DUP (?)
PUBLIC _parts
_parts LABEL BYTE
    DB 1824 DUP (?)
    DB 864 DUP (?)
PUBLIC _numbered_parts
_numbered_parts LABEL BYTE
    DB 340 DUP (?)
    DB 12 DUP (?)
PUBLIC _sponsors
_sponsors LABEL BYTE
    DB 676 DUP (?)
    DB 12 DUP (?)
PUBLIC _commercial_manager_names
_commercial_manager_names LABEL BYTE
    DB 672 DUP (?)
PUBLIC _spare_results
_spare_results LABEL BYTE
    DB 784 DUP (?)
PUBLIC _original_manager_names
_original_manager_names LABEL BYTE
    DB 320 DUP (?)
PUBLIC _points_for_place
_points_for_place LABEL BYTE
    DB 40 DUP (?)
PUBLIC _points_for_fastest_lap
_points_for_fastest_lap LABEL BYTE
    DB 2 DUP (?)
PUBLIC _points_for_pole
_points_for_pole LABEL BYTE
    DB 6 DUP (?)
PUBLIC _original_manufacturer_names
_original_manufacturer_names LABEL BYTE
    DB 4 DUP (?)
    DB 316 DUP (?)
PUBLIC _invented_names
_invented_names LABEL BYTE
    DB 1000 DUP (?)
PUBLIC _unsaved_changes
_unsaved_changes LABEL BYTE
    DB 8 DUP (?)
PUBLIC _designers
_designers LABEL BYTE
    DB 2512 DUP (?)
PUBLIC _settings
_settings LABEL BYTE
    DB 120 DUP (?)
    DB 8 DUP (?)
PUBLIC _chassis
_chassis LABEL BYTE
    DB 6480 DUP (?)
PUBLIC _manufacturer_names
_manufacturer_names LABEL BYTE
    DB 320 DUP (?)
PUBLIC _original_engine_names
_original_engine_names LABEL BYTE
    DB 4 DUP (?)
    DB 316 DUP (?)
PUBLIC _original_designer_names
_original_designer_names LABEL BYTE
    DB 4 DUP (?)
    DB 668 DUP (?)
PUBLIC _tracks
_tracks LABEL BYTE
    DB 2960 DUP (?)
PUBLIC _original_commercial_manager_names
_original_commercial_manager_names LABEL BYTE
    DB 4 DUP (?)
    DB 656 DUP (?)
PUBLIC _asking_price
_asking_price LABEL BYTE
    DB 4 DUP (?)
PUBLIC _driver_offer_was_made
_driver_offer_was_made LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_after_draw
_page_after_draw LABEL BYTE
    DB 4 DUP (?)
PUBLIC _letter_staff_kind
_letter_staff_kind LABEL BYTE
    DB 4 DUP (?)
PUBLIC _offered_driver
_offered_driver LABEL BYTE
    DB 4 DUP (?)
PUBLIC _marked_driver
_marked_driver LABEL BYTE
    DB 4 DUP (?)
PUBLIC _letter_y
_letter_y LABEL BYTE
    DB 4 DUP (?)
PUBLIC _sponsor_order
_sponsor_order LABEL BYTE
    DB 312 DUP (?)
PUBLIC _replaced_driver
_replaced_driver LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_subject_before
_page_subject_before LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_subject_is_new
_page_subject_is_new LABEL BYTE
    DB 4 DUP (?)
PUBLIC _contract_age
_contract_age LABEL BYTE
    DB 1 DUP (?)
PUBLIC _marked_hire_seat
_marked_hire_seat LABEL BYTE
    DB 3 DUP (?)
PUBLIC _letter_subject
_letter_subject LABEL BYTE
    DB 8 DUP (?)
PUBLIC _marked_driver_row
_marked_driver_row LABEL BYTE
    DB 4 DUP (?)
PUBLIC _illegal_letter_number
_illegal_letter_number LABEL BYTE
    DB 4 DUP (?)
PUBLIC _chosen_seat
_chosen_seat LABEL BYTE
    DB 4 DUP (?)
    DB 96 DUP (?)
PUBLIC _main_saved_screen
_main_saved_screen LABEL BYTE
    DB 4 DUP (?)
PUBLIC _saved_screen
_saved_screen LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _picture_area
_picture_area LABEL BYTE
    DB 16 DUP (?)
PUBLIC _menu_strip_file
_menu_strip_file LABEL BYTE
    DB 8000 DUP (?)
PUBLIC _unread_main_page_number
_unread_main_page_number LABEL BYTE
    DB 4 DUP (?)
PUBLIC _menu_last_line
_menu_last_line LABEL BYTE
    DB 4 DUP (?)
PUBLIC _left_out_icon_count
_left_out_icon_count LABEL BYTE
    DB 8 DUP (?)
PUBLIC _tick_cross_pictures
_tick_cross_pictures LABEL BYTE
    DB 4320 DUP (?)
PUBLIC _sound_options_return
_sound_options_return LABEL BYTE
    DB 4 DUP (?)
PUBLIC _cheats_on
_cheats_on LABEL BYTE
    DB 1 DUP (?)
PUBLIC _test_is_under_way
_test_is_under_way LABEL BYTE
    DB 3 DUP (?)
PUBLIC _toolbar_first_control
_toolbar_first_control LABEL BYTE
    DB 4 DUP (?)
    DB 52 DUP (?)
PUBLIC _toolbar_choices
_toolbar_choices LABEL BYTE
    DB 1 DUP (?)
PUBLIC _toolbar_choice_is_on
_toolbar_choice_is_on LABEL BYTE
    DB 95 DUP (?)
PUBLIC _moved_icon
_moved_icon LABEL BYTE
    DB 1 DUP (?)
PUBLIC _moved_icon_is_on
_moved_icon_is_on LABEL BYTE
    DB 1 DUP (?)
PUBLIC _unread_credits_flag
_unread_credits_flag LABEL BYTE
    DB 1 DUP (?)
PUBLIC _secret_letters_typed
_secret_letters_typed LABEL BYTE
    DB 1 DUP (?)
PUBLIC _offer_control_count
_offer_control_count LABEL BYTE
    DB 4 DUP (?)
PUBLIC _menu_area_left
_menu_area_left LABEL BYTE
    DB 2 DUP (?)
PUBLIC _menu_area_top
_menu_area_top LABEL BYTE
    DB 2 DUP (?)
PUBLIC _menu_area_right
_menu_area_right LABEL BYTE
    DB 2 DUP (?)
PUBLIC _menu_area_bottom
_menu_area_bottom LABEL BYTE
    DB 2 DUP (?)
PUBLIC _unread_cheat_flag
_unread_cheat_flag LABEL BYTE
    DB 1 DUP (?)
PUBLIC _icons_on_toolbar
_icons_on_toolbar LABEL BYTE
    DB 3 DUP (?)
PUBLIC _picture_target
_picture_target LABEL BYTE
    DB 4 DUP (?)
    DB 264 DUP (?)
PUBLIC _mixed_picture
_mixed_picture LABEL BYTE
    DB 12000 DUP (?)
PUBLIC _shading
_shading LABEL BYTE
    DB 4096 DUP (?)
PUBLIC _picture_target_start
_picture_target_start LABEL BYTE
    DB 4 DUP (?)
PUBLIC _larger_distance
_larger_distance LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _panel_draw
_panel_draw LABEL BYTE
    DB 4 DUP (?)
PUBLIC _panel_handler
_panel_handler LABEL BYTE
    DB 4 DUP (?)
PUBLIC _unread_panel_number
_unread_panel_number LABEL BYTE
    DB 4 DUP (?)
PUBLIC _class_instance
_class_instance LABEL BYTE
    DB 4 DUP (?)
PUBLIC _file_name_buffer
_file_name_buffer LABEL BYTE
    DB 48 DUP (?)
PUBLIC _mouse_x
_mouse_x LABEL BYTE
    DB 4 DUP (?)
PUBLIC _mouse_y
_mouse_y LABEL BYTE
    DB 4 DUP (?)
PUBLIC _common_button_pictures
_common_button_pictures LABEL BYTE
    DB 4 DUP (?)
PUBLIC _main_button_pictures
_main_button_pictures LABEL BYTE
    DB 4 DUP (?)
PUBLIC _thin_font
_thin_font LABEL BYTE
    DB 4 DUP (?)
PUBLIC _panel_y
_panel_y LABEL BYTE
    DB 12 DUP (?)
PUBLIC _parts_suppliers
_parts_suppliers LABEL BYTE
    DB 180 DUP (?)
    DB 1036 DUP (?)
PUBLIC _tyre_suppliers
_tyre_suppliers LABEL BYTE
    DB 180 DUP (?)
    DB 12 DUP (?)
PUBLIC _big_font
_big_font LABEL BYTE
    DB 57344 DUP (?)
PUBLIC _font_15
_font_15 LABEL BYTE
    DB 57344 DUP (?)
PUBLIC _window_dc
_window_dc LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _text_buffer
_text_buffer LABEL BYTE
    DB 272 DUP (?)
PUBLIC _game_path
_game_path LABEL BYTE
    DB 272 DUP (?)
PUBLIC _team_logo
_team_logo LABEL BYTE
    DB 1024 DUP (?)
PUBLIC _panel_buttons_20
_panel_buttons_20 LABEL BYTE
    DB 2400 DUP (?)
PUBLIC _grouped_text
_grouped_text LABEL BYTE
    DB 32 DUP (?)
PUBLIC _panel_buttons_16
_panel_buttons_16 LABEL BYTE
    DB 4 DUP (?)
    DB 1532 DUP (?)
PUBLIC _panel_buttons_8
_panel_buttons_8 LABEL BYTE
    DB 4 DUP (?)
    DB 1148 DUP (?)
PUBLIC _menus_are_on
_menus_are_on LABEL BYTE
    DB 4 DUP (?)
PUBLIC _control_pictures
_control_pictures LABEL BYTE
    DB 4 DUP (?)
PUBLIC _submenu_is_open
_submenu_is_open LABEL BYTE
    DB 8 DUP (?)
PUBLIC _command_line_save
_command_line_save LABEL BYTE
    DB 4 DUP (?)
PUBLIC _save_to_load
_save_to_load LABEL BYTE
    DB 4 DUP (?)
    DB 200 DUP (?)
PUBLIC _player_team
_player_team LABEL BYTE
    DB 16 DUP (?)
PUBLIC _menu_box_tiles
_menu_box_tiles LABEL BYTE
    DB 4 DUP (?)
    DB 3068 DUP (?)
PUBLIC _game_folder
_game_folder LABEL BYTE
    DB 260 DUP (?)
PUBLIC _framebuffer
_framebuffer LABEL BYTE
    DB 4 DUP (?)
PUBLIC _text_colour
_text_colour LABEL BYTE
    DB 8 DUP (?)
PUBLIC _panel_text
_panel_text LABEL BYTE
    DB 9504 DUP (?)
PUBLIC _main_memory_dc
_main_memory_dc LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _security_firms
_security_firms LABEL BYTE
    DB 216 DUP (?)
PUBLIC _glyph_index
_glyph_index LABEL BYTE
    DB 8 DUP (?)
PUBLIC _panel_pictures
_panel_pictures LABEL BYTE
    DB 23552 DUP (?)
PUBLIC _game_is_active
_game_is_active LABEL BYTE
    DB 4 DUP (?)
PUBLIC _glyph_x
_glyph_x LABEL BYTE
    DB 4 DUP (?)
PUBLIC _glyph_y
_glyph_y LABEL BYTE
    DB 8 DUP (?)
PUBLIC _panel_controls
_panel_controls LABEL BYTE
    DB 12160 DUP (?)
PUBLIC _buffer_handles
_buffer_handles LABEL BYTE
    DB 4 DUP (?)
PUBLIC _main_button_pictures_handle
_main_button_pictures_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _large_buttons_handle
_large_buttons_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_button_pictures_handle
_page_button_pictures_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _scratch_buffer_handle
_scratch_buffer_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _graphics_buffer_handle
_graphics_buffer_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _thin_font_handle
_thin_font_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _icon_bar_pictures_handle
_icon_bar_pictures_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _control_sheet_mono_2_handle
_control_sheet_mono_2_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _control_sheet_colour_2_handle
_control_sheet_colour_2_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _common_button_pictures_handle
_common_button_pictures_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _control_sheet_mono_handle
_control_sheet_mono_handle LABEL BYTE
    DB 4 DUP (?)
PUBLIC _control_sheet_colour_handle
_control_sheet_colour_handle LABEL BYTE
    DB 4 DUP (?)
    DB 795 DUP (?)
PUBLIC _menu_mode
_menu_mode LABEL BYTE
    DB 1 DUP (?)
PUBLIC _submenu_line_value
_submenu_line_value LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _title_buffer
_title_buffer LABEL BYTE
    DB 256 DUP (?)
PUBLIC _kept_team_bar_shown
_kept_team_bar_shown LABEL BYTE
    DB 4 DUP (?)
PUBLIC _page_subject
_page_subject LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _fuel_suppliers
_fuel_suppliers LABEL BYTE
    DB 180 DUP (?)
    DB 12 DUP (?)
PUBLIC _game_colours
_game_colours LABEL BYTE
    DB 768 DUP (?)
PUBLIC _page_button_pictures
_page_button_pictures LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _delayed_call
_delayed_call LABEL BYTE
    DB 4 DUP (?)
PUBLIC _delayed_panel_call
_delayed_panel_call LABEL BYTE
    DB 4 DUP (?)
PUBLIC _game_drive
_game_drive LABEL BYTE
    DB 4 DUP (?)
PUBLIC _panel_x
_panel_x LABEL BYTE
    DB 4 DUP (?)
PUBLIC _ui_mode
_ui_mode LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _screen_bitmap
_screen_bitmap LABEL BYTE
    DB 1064 DUP (?)
PUBLIC _staff_kind
_staff_kind LABEL BYTE
    DB 4 DUP (?)
PUBLIC _main_window
_main_window LABEL BYTE
    DB 4 DUP (?)
PUBLIC _panel_height
_panel_height LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _regular_font
_regular_font LABEL BYTE
    DB 57344 DUP (?)
PUBLIC _submenu_parent_line
_submenu_parent_line LABEL BYTE
    DB 4 DUP (?)
PUBLIC _graphics_buffer
_graphics_buffer LABEL BYTE
    DB 4 DUP (?)
PUBLIC _app_instance
_app_instance LABEL BYTE
    DB 4 DUP (?)
PUBLIC _panel_width
_panel_width LABEL BYTE
    DB 4 DUP (?)
PUBLIC _icon_bar_pictures
_icon_bar_pictures LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _control_sheet_mono
_control_sheet_mono LABEL BYTE
    DB 4 DUP (?)
PUBLIC _control_sheet_colour
_control_sheet_colour LABEL BYTE
    DB 4 DUP (?)
PUBLIC _control_sheet_mono_2
_control_sheet_mono_2 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _control_sheet_colour_2
_control_sheet_colour_2 LABEL BYTE
    DB 8 DUP (?)
PUBLIC _panel_large_pictures
_panel_large_pictures LABEL BYTE
    DB 4 DUP (?)
PUBLIC _large_buttons
_large_buttons LABEL BYTE
    DB 4 DUP (?)
PUBLIC _mouse_is_in_submenu
_mouse_is_in_submenu LABEL BYTE
    DB 4 DUP (?)
PUBLIC _memory_dc
_memory_dc LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _small_pictures
_small_pictures LABEL BYTE
    DB 2400 DUP (?)
PUBLIC _letter_font_2
_letter_font_2 LABEL BYTE
    DB 57344 DUP (?)
PUBLIC _letter_font
_letter_font LABEL BYTE
    DB 57344 DUP (?)
PUBLIC _scratch_buffer
_scratch_buffer LABEL BYTE
    DB 4 DUP (?)
PUBLIC _palette
_palette LABEL BYTE
    DB 4 DUP (?)
    DB 8 DUP (?)
PUBLIC _panel_title
_panel_title LABEL BYTE
    DB 4 DUP (?)
    DB 52 DUP (?)
PUBLIC _page_timer_call
_page_timer_call LABEL BYTE
    DB 4 DUP (?)
PUBLIC _second_timer_call
_second_timer_call LABEL BYTE
    DB 4 DUP (?)
PUBLIC _window_handle
_window_handle LABEL BYTE
    DB 4 DUP (?)
    DB 12 DUP (?)
PUBLIC _menu_lines
_menu_lines LABEL BYTE
    DB 304 DUP (?)

; src/platform/main.c copies the starting values of these records from src/game/data/season.c.
ALIGN 8
PUBLIC _game_settings
_game_settings LABEL BYTE
    DB 8 DUP (?)
PUBLIC _current_year
_current_year LABEL BYTE
    DB 2 DUP (?)
PUBLIC _advice_seen
_advice_seen LABEL BYTE
    DB 4 DUP (?)
PUBLIC _advice_seen_2
_advice_seen_2 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _advice_seen_3
_advice_seen_3 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _advice_seen_4
_advice_seen_4 LABEL BYTE
    DB 4 DUP (?)
PUBLIC _past_winning_teams
_past_winning_teams LABEL BYTE
    DB 40 DUP (?)
PUBLIC _past_team_points
_past_team_points LABEL BYTE
    DB 80 DUP (?)
PUBLIC _past_winning_drivers
_past_winning_drivers LABEL BYTE
    DB 40 DUP (?)
PUBLIC _past_winning_driver_teams
_past_winning_driver_teams LABEL BYTE
    DB 40 DUP (?)
PUBLIC _past_driver_points
_past_driver_points LABEL BYTE
    DB 86 DUP (?)
PUBLIC _game_settings_end
_game_settings_end LABEL BYTE
ALIGN 8
PUBLIC _currency_choice
_currency_choice LABEL BYTE
    DB 4 DUP (?)
PUBLIC _career_length
_career_length LABEL BYTE
    DB 2 DUP (?)
PUBLIC _game_difficulty
_game_difficulty LABEL BYTE
    DB 2 DUP (?)
PUBLIC _time_control_minutes
_time_control_minutes LABEL BYTE
    DB 1 DUP (?)
PUBLIC _unread_time_control_byte
_unread_time_control_byte LABEL BYTE
    DB 1 DUP (?)
PUBLIC _time_limit_minutes
_time_limit_minutes LABEL BYTE
    DB 2 DUP (?)
PUBLIC _currency_choice_end
_currency_choice_end LABEL BYTE
game_variables ENDS

END
