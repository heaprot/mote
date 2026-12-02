/*
 * MoTE, *the* modal text editor.
 *
 * Copyright (C) 2026- Vladislav Kurbakov <heaprot@undecla.red>
 *
 * SPDX-License-Identifier: AGPL-3.0-or-later
 *
 * This source file is part of Mote, a piece of free-as-in-freedom software.
 * Permission to redistribute and modify it is granted under the terms of the
 * GNU Affero General Public License, version 3 or any subsequent version
 * published by the Free Software Foundation.
 *
 * Native plugins linking libmote fall under the "combined work" as per FSF, so
 * be sure to publish the source when distributing such a plugin.
 *
 * No warranty is provided, including any implied warranty of "MERCHANTABILITY"
 * or "FITNESS FOR A PARTICULAR PURPOSE," hear that? An editor dismantling its
 * own premise! *Allegedly* you won't regret, but it's not something I'd bet my
 * entire savings on. Also, you don't pay me, and it's not like I expect you to.
 *
 * The full text of the license can be found in the "LICENSE" file, along with
 * all the legal disclaimers and other stuff you won't read.
 *
 * Enjoy!
 */

#ifndef mote_terminfo_h
#define mote_terminfo_h

#include "bool.h"
#include "int.h"

typedef enum terminfo_magic
{
    terminfo16_magic = 0432,
    terminfo32_magic = 01036,
} terminfo_magic;

enum
{
    terminfo_capability_absent    = -1,
    terminfo_capability_cancelled = -2,
};

typedef struct terminfo
{
    const void* data;

    struct
    {
        u16 magic;

        struct
        {
            u16 names;
            u16 bools;
            u16 nums;
            struct
            {
                u16 entries;
                u16 bytes;
            } string;
        } size;

        struct
        {
            const char* names;
            const bool* bools;
            const void* nums;
            struct
            {
                const void* offsets;
                const char* table;
            } string;
        } location;
    } canonical;
} terminfo;

bool terminfo_init(
    terminfo*,
    const void* data);

typedef struct terminfo_lookup_env
{
    const char *terminfo;
    const char *home;
    const char *terminfo_dirs;
    const char *default_dir;
} terminfo_lookup_env;

bool terminfo_path_lookup(
    const char* name,
    const terminfo_lookup_env* env,
    char* out,
    usize outsize);

typedef enum terminfo_bool
{
    /// Cursor-left-one wraps from column 0 to the last column.
    tib_auto_left_margin, tib_bw = tib_auto_left_margin,
    /// On reaching the right margin, output wraps automatically to the next line.
    tib_auto_right_margin, tib_am = tib_auto_right_margin,
    /// Beehive convention: F1 sends Escape and F2 sends Ctrl-C.
    tib_no_esc_ctlc, tib_xsb = tib_no_esc_ctlc,
    /// Overwriting a character does not erase its standout rendition.
    tib_ceol_standout_glitch, tib_xhp = tib_ceol_standout_glitch,
    /// A newline after printing at the right margin may be ignored because of automatic wrap.
    tib_eat_newline_glitch, tib_xenl = tib_eat_newline_glitch,
    /// On hard-copy output, printing a blank can erase an overstruck character.
    tib_erase_overstrike, tib_eo = tib_erase_overstrike,
    /// Generic line type rather than a specific terminal (e.g. dialup or switch line).
    tib_generic_type, tib_gn = tib_generic_type,
    /// Hard-copy terminal: output is printed rather than displayed on a screen.
    tib_hard_copy, tib_hc = tib_hard_copy,
    /// Has a Meta key that sets the high (eighth) bit of the following character.
    tib_has_meta_key, tib_km = tib_has_meta_key,
    /// Has a separate status line in addition to the main display.
    tib_has_status_line, tib_hs = tib_has_status_line,
    /// NUL characters have special significance in insert mode and are not harmless padding.
    tib_insert_null_glitch, tib_in = tib_insert_null_glitch,
    /// Terminal memory can retain lines scrolled above the visible screen.
    tib_memory_above, tib_da = tib_memory_above,
    /// Terminal memory can retain lines scrolled below the visible screen.
    tib_memory_below, tib_db = tib_memory_below,
    /// Cursor motion does not require leaving insert mode.
    tib_move_insert_mode, tib_mir = tib_move_insert_mode,
    /// Cursor motion does not require leaving standout mode.
    tib_move_standout_mode, tib_msgr = tib_move_standout_mode,
    /// Printing at a character position can overstrike the character already there.
    tib_over_strike, tib_os = tib_over_strike,
    /// Escape sequences can be used while editing the status line.
    tib_status_line_esc_ok, tib_eslok = tib_status_line_esc_ok,
    /// Tabs are destructive; standout changes use magic-cookie cells that consume screen columns.
    tib_dest_tabs_magic_smso, tib_xt = tib_dest_tabs_magic_smso,
    /// Cannot display tilde (~) as a printable character; associated with Hazeltine terminals.
    tib_tilde_glitch, tib_hz = tib_tilde_glitch,
    /// Underlining is made by overstriking each character with the underline character.
    tib_transparent_underline, tib_ul = tib_transparent_underline,
    /// Uses XON/XOFF software flow control (Ctrl-S pauses output; Ctrl-Q resumes it).
    tib_xon_xoff, tib_xon = tib_xon_xoff,
    /// Padding bytes are ineffective; output must be paced using XON/XOFF flow control.
    tib_needs_xon_xoff, tib_nxon = tib_needs_xon_xoff,
    /// Printer output is not echoed on the terminal screen.
    tib_prtr_silent, tib_mc5i = tib_prtr_silent,
    /// Cursor is difficult to see or locate on the screen.
    tib_hard_cursor, tib_chts = tib_hard_cursor,
    /// rmcup does not restore the screen contents from before smcup.
    tib_non_rev_rmcup, tib_nrrmc = tib_non_rev_rmcup,
    /// No pad character is available for transmitting padding bytes.
    tib_no_pad_char, tib_npc = tib_no_pad_char,
    /// Scrolling within the region does not destroy screen contents outside it.
    tib_non_dest_scroll_region, tib_ndscr = tib_non_dest_scroll_region,
    /// Terminal can change the colors assigned to existing color registers.
    tib_can_change, tib_ccc = tib_can_change,
    /// Erased cells use the current background color instead of the default background.
    tib_back_color_erase, tib_bce = tib_back_color_erase,
    /// Color selection uses hue, lightness, and saturation rather than RGB components.
    tib_hue_lightness_saturation, tib_hls = tib_hue_lightness_saturation,
    /// Absolute horizontal positioning (hpa/mhpa) supports motion only to the right.
    tib_col_addr_glitch, tib_xhpa = tib_col_addr_glitch,
    /// Sending carriage return (cr) exits micro-motion mode.
    tib_cr_cancels_micro_mode, tib_crxm = tib_cr_cancels_micro_mode,
    /// Changing the printer's character set requires an operator to change its print wheel.
    tib_has_print_wheel, tib_daisy = tib_has_print_wheel,
    /// Absolute vertical positioning (vpa/mvpa) supports motion only downward.
    tib_row_addr_glitch, tib_xvpa = tib_row_addr_glitch,
    /// Printing in the last column returns the cursor to column 0 without advancing the line.
    tib_semi_auto_right_margin, tib_sam = tib_semi_auto_right_margin,
    /// Changing characters-per-inch pitch also changes horizontal print resolution.
    tib_cpi_changes_res, tib_cpix = tib_cpi_changes_res,
    /// Changing lines-per-inch pitch also changes vertical print resolution.
    tib_lpi_changes_res, tib_lpix = tib_lpi_changes_res,
    tib_n,
} terminfo_bool;

typedef enum terminfo_num
{
    /// Number of columns in a line.
    tin_columns, tin_cols = tin_columns,
    /// Tabs initially every # spaces.
    tin_init_tabs, tin_it = tin_init_tabs,
    /// Number of lines on screen or page.
    tin_screen_lines, tin_lines = tin_screen_lines,
    /// Lines of memory if > line. 0 means varies.
    tin_lines_of_memory, tin_lm = tin_lines_of_memory,
    /// Number of blank characters left by smso or rmso.
    tin_magic_cookie_glitch, tin_xmc = tin_magic_cookie_glitch,
    /// Lowest baud rate where padding needed.
    tin_padding_baud_rate, tin_pb = tin_padding_baud_rate,
    /// Virtual terminal number (CB/unix).
    tin_virtual_terminal, tin_vt = tin_virtual_terminal,
    /// Number of columns in status line.
    tin_width_status_line, tin_wsl = tin_width_status_line,
    /// Number of labels on screen.
    tin_num_labels, tin_nlab = tin_num_labels,
    /// Rows in each label.
    tin_label_height, tin_lh = tin_label_height,
    /// Columns in each label.
    tin_label_width, tin_lw = tin_label_width,
    /// Maximum combined attributes terminal can handle.
    tin_max_attributes, tin_ma = tin_max_attributes,
    /// Maximum number of definable windows.
    tin_maximum_windows, tin_wnum = tin_maximum_windows,
    /// Maximum number of colors on screen.
    tin_max_colors, tin_colors = tin_max_colors,
    /// Maximum number of color-pairs on the screen.
    tin_max_pairs, tin_pairs = tin_max_pairs,
    /// Video attributes that cannot be used with colors.
    tin_no_color_video, tin_ncv = tin_no_color_video,
    /// Numbers of bytes buffered before printing.
    tin_buffer_capacity, tin_bufsz = tin_buffer_capacity,
    /// Spacing of pins vertically in pins per inch.
    tin_dot_vert_spacing, tin_spinv = tin_dot_vert_spacing,
    /// Spacing of dots horizontally in dots per inch.
    tin_dot_horz_spacing, tin_spinh = tin_dot_horz_spacing,
    /// Maximum value in micro_..._address.
    tin_max_micro_address, tin_maddr = tin_max_micro_address,
    /// Maximum value in parm_..._micro.
    tin_max_micro_jump, tin_mjump = tin_max_micro_jump,
    /// Character step size when in micro mode.
    tin_micro_col_size, tin_mcs = tin_micro_col_size,
    /// Line step size when in micro mode.
    tin_micro_line_size, tin_mls = tin_micro_line_size,
    /// Numbers of pins in print-head.
    tin_number_of_pins, tin_npins = tin_number_of_pins,
    /// Horizontal resolution in units per line.
    tin_output_res_char, tin_orc = tin_output_res_char,
    /// Vertical resolution in units per line.
    tin_output_res_line, tin_orl = tin_output_res_line,
    /// Horizontal resolution in units per inch.
    tin_output_res_horz_inch, tin_orhi = tin_output_res_horz_inch,
    /// Vertical resolution in units per inch.
    tin_output_res_vert_inch, tin_orvi = tin_output_res_vert_inch,
    /// Print rate in characters per second.
    tin_print_rate, tin_cps = tin_print_rate,
    /// Character step size when in double wide mode.
    tin_wide_char_size, tin_widcs = tin_wide_char_size,
    /// Number of buttons on mouse.
    tin_buttons, tin_btns = tin_buttons,
    /// Number of passes for each bit-image row.
    tin_bit_image_entwining, tin_bitwin = tin_bit_image_entwining,
    /// Type of bit-image device.
    tin_bit_image_type, tin_bitype = tin_bit_image_type,
    tin_n,
} terminfo_num;

typedef enum terminfo_string
{
    /// Back tab.
    tis_back_tab, tis_cbt = tis_back_tab,
    /// Audible signal (bell).
    tis_bell, tis_bel = tis_bell,
    /// Carriage return.
    tis_carriage_return, tis_cr = tis_carriage_return,
    /// Change region to line #1 to line #2.
    tis_change_scroll_region, tis_csr = tis_change_scroll_region,
    /// Clear all tab stops.
    tis_clear_all_tabs, tis_tbc = tis_clear_all_tabs,
    /// Clear screen and home cursor.
    tis_clear_screen, tis_clear = tis_clear_screen,
    /// Clear to end of line.
    tis_clr_eol, tis_el = tis_clr_eol,
    /// Clear to end of screen.
    tis_clr_eos, tis_ed = tis_clr_eos,
    /// Horizontal position #1, absolute.
    tis_column_address, tis_hpa = tis_column_address,
    /// Terminal settable cmd character in prototype !?
    tis_command_character, tis_cmdch = tis_command_character,
    /// Move to row #1 columns #2.
    tis_cursor_address, tis_cup = tis_cursor_address,
    /// Down one line.
    tis_cursor_down, tis_cud1 = tis_cursor_down,
    /// Home cursor (if no cup).
    tis_cursor_home, tis_home = tis_cursor_home,
    /// Make cursor invisible.
    tis_cursor_invisible, tis_civis = tis_cursor_invisible,
    /// Move left one space.
    tis_cursor_left, tis_cub1 = tis_cursor_left,
    /// Memory relative cursor addressing, move to row #1 columns #2.
    tis_cursor_mem_address, tis_mrcup = tis_cursor_mem_address,
    /// Make cursor appear normal (undo civis/cvvis).
    tis_cursor_normal, tis_cnorm = tis_cursor_normal,
    /// Non-destructive space (move right one space).
    tis_cursor_right, tis_cuf1 = tis_cursor_right,
    /// Last line, first column (if no cup).
    tis_cursor_to_ll, tis_ll = tis_cursor_to_ll,
    /// Up one line.
    tis_cursor_up, tis_cuu1 = tis_cursor_up,
    /// Make cursor very visible.
    tis_cursor_visible, tis_cvvis = tis_cursor_visible,
    /// Delete character.
    tis_delete_character, tis_dch1 = tis_delete_character,
    /// Delete line.
    tis_delete_line, tis_dl1 = tis_delete_line,
    /// Disable status line.
    tis_dis_status_line, tis_dsl = tis_dis_status_line,
    /// Half a line down.
    tis_down_half_line, tis_hd = tis_down_half_line,
    /// Start alternate character set.
    tis_enter_alt_charset_mode, tis_smacs = tis_enter_alt_charset_mode,
    /// Turn on blinking.
    tis_enter_blink_mode, tis_blink = tis_enter_blink_mode,
    /// Turn on bold (extra bright) mode.
    tis_enter_bold_mode, tis_bold = tis_enter_bold_mode,
    /// String to start programs using cup.
    tis_enter_ca_mode, tis_smcup = tis_enter_ca_mode,
    /// Enter delete mode.
    tis_enter_delete_mode, tis_smdc = tis_enter_delete_mode,
    /// Turn on half-bright mode.
    tis_enter_dim_mode, tis_dim = tis_enter_dim_mode,
    /// Enter insert mode.
    tis_enter_insert_mode, tis_smir = tis_enter_insert_mode,
    /// Turn on blank mode (characters invisible).
    tis_enter_secure_mode, tis_invis = tis_enter_secure_mode,
    /// Turn on protected mode.
    tis_enter_protected_mode, tis_prot = tis_enter_protected_mode,
    /// Turn on reverse video mode.
    tis_enter_reverse_mode, tis_rev = tis_enter_reverse_mode,
    /// Begin standout mode.
    tis_enter_standout_mode, tis_smso = tis_enter_standout_mode,
    /// Begin underline mode.
    tis_enter_underline_mode, tis_smul = tis_enter_underline_mode,
    /// Erase #1 characters.
    tis_erase_chars, tis_ech = tis_erase_chars,
    /// End alternate character set.
    tis_exit_alt_charset_mode, tis_rmacs = tis_exit_alt_charset_mode,
    /// Turn off all attributes.
    tis_exit_attribute_mode, tis_sgr0 = tis_exit_attribute_mode,
    /// Strings to end programs using cup.
    tis_exit_ca_mode, tis_rmcup = tis_exit_ca_mode,
    /// End delete mode.
    tis_exit_delete_mode, tis_rmdc = tis_exit_delete_mode,
    /// Exit insert mode.
    tis_exit_insert_mode, tis_rmir = tis_exit_insert_mode,
    /// Exit standout mode.
    tis_exit_standout_mode, tis_rmso = tis_exit_standout_mode,
    /// Exit underline mode.
    tis_exit_underline_mode, tis_rmul = tis_exit_underline_mode,
    /// Visible bell (may not move cursor).
    tis_flash_screen, tis_flash = tis_flash_screen,
    /// Hardcopy terminal page eject.
    tis_form_feed, tis_ff = tis_form_feed,
    /// Return from status line.
    tis_from_status_line, tis_fsl = tis_from_status_line,
    /// Initialization string.
    tis_init_1string, tis_is1 = tis_init_1string,
    /// Initialization string.
    tis_init_2string, tis_is2 = tis_init_2string,
    /// Initialization string.
    tis_init_3string, tis_is3 = tis_init_3string,
    /// Name of initialization file.
    tis_init_file, tis_if = tis_init_file,
    /// Insert character.
    tis_insert_character, tis_ich1 = tis_insert_character,
    /// Insert line.
    tis_insert_line, tis_il1 = tis_insert_line,
    /// Insert padding after inserted character.
    tis_insert_padding, tis_ip = tis_insert_padding,
    /// Backspace key.
    tis_key_backspace, tis_kbs = tis_key_backspace,
    /// Clear-all-tabs key.
    tis_key_catab, tis_ktbc = tis_key_catab,
    /// Clear-screen or erase key.
    tis_key_clear, tis_kclr = tis_key_clear,
    /// Clear-tab key.
    tis_key_ctab, tis_kctab = tis_key_ctab,
    /// Delete-character key.
    tis_key_dc, tis_kdch1 = tis_key_dc,
    /// Delete-line key.
    tis_key_dl, tis_kdl1 = tis_key_dl,
    /// Down-arrow key.
    tis_key_down, tis_kcud1 = tis_key_down,
    /// Sent by rmir or smir in insert mode.
    tis_key_eic, tis_krmir = tis_key_eic,
    /// Clear-to-end-of-line key.
    tis_key_eol, tis_kel = tis_key_eol,
    /// Clear-to-end-of-screen key.
    tis_key_eos, tis_ked = tis_key_eos,
    /// F0 function key.
    tis_key_f0, tis_kf0 = tis_key_f0,
    /// F1 function key.
    tis_key_f1, tis_kf1 = tis_key_f1,
    /// F10 function key.
    tis_key_f10, tis_kf10 = tis_key_f10,
    /// F2 function key.
    tis_key_f2, tis_kf2 = tis_key_f2,
    /// F3 function key.
    tis_key_f3, tis_kf3 = tis_key_f3,
    /// F4 function key.
    tis_key_f4, tis_kf4 = tis_key_f4,
    /// F5 function key.
    tis_key_f5, tis_kf5 = tis_key_f5,
    /// F6 function key.
    tis_key_f6, tis_kf6 = tis_key_f6,
    /// F7 function key.
    tis_key_f7, tis_kf7 = tis_key_f7,
    /// F8 function key.
    tis_key_f8, tis_kf8 = tis_key_f8,
    /// F9 function key.
    tis_key_f9, tis_kf9 = tis_key_f9,
    /// Home key.
    tis_key_home, tis_khome = tis_key_home,
    /// Insert-character key.
    tis_key_ic, tis_kich1 = tis_key_ic,
    /// Insert-line key.
    tis_key_il, tis_kil1 = tis_key_il,
    /// Left-arrow key.
    tis_key_left, tis_kcub1 = tis_key_left,
    /// Lower-left key (home down).
    tis_key_ll, tis_kll = tis_key_ll,
    /// Next-page key.
    tis_key_npage, tis_knp = tis_key_npage,
    /// Previous-page key.
    tis_key_ppage, tis_kpp = tis_key_ppage,
    /// Right-arrow key.
    tis_key_right, tis_kcuf1 = tis_key_right,
    /// Scroll-forward key.
    tis_key_sf, tis_kind = tis_key_sf,
    /// Scroll-backward key.
    tis_key_sr, tis_kri = tis_key_sr,
    /// Set-tab key.
    tis_key_stab, tis_khts = tis_key_stab,
    /// Up-arrow key.
    tis_key_up, tis_kcuu1 = tis_key_up,
    /// Leave 'keyboard_transmit' mode.
    tis_keypad_local, tis_rmkx = tis_keypad_local,
    /// Enter 'keyboard_transmit' mode.
    tis_keypad_xmit, tis_smkx = tis_keypad_xmit,
    /// Label on function key f0 if not f0.
    tis_lab_f0, tis_lf0 = tis_lab_f0,
    /// Label on function key f1 if not f1.
    tis_lab_f1, tis_lf1 = tis_lab_f1,
    /// Label on function key f10 if not f10.
    tis_lab_f10, tis_lf10 = tis_lab_f10,
    /// Label on function key f2 if not f2.
    tis_lab_f2, tis_lf2 = tis_lab_f2,
    /// Label on function key f3 if not f3.
    tis_lab_f3, tis_lf3 = tis_lab_f3,
    /// Label on function key f4 if not f4.
    tis_lab_f4, tis_lf4 = tis_lab_f4,
    /// Label on function key f5 if not f5.
    tis_lab_f5, tis_lf5 = tis_lab_f5,
    /// Label on function key f6 if not f6.
    tis_lab_f6, tis_lf6 = tis_lab_f6,
    /// Label on function key f7 if not f7.
    tis_lab_f7, tis_lf7 = tis_lab_f7,
    /// Label on function key f8 if not f8.
    tis_lab_f8, tis_lf8 = tis_lab_f8,
    /// Label on function key f9 if not f9.
    tis_lab_f9, tis_lf9 = tis_lab_f9,
    /// Turn off meta mode.
    tis_meta_off, tis_rmm = tis_meta_off,
    /// Turn on meta mode (8th-bit on).
    tis_meta_on, tis_smm = tis_meta_on,
    /// Newline (behave like cr followed by lf).
    tis_newline, tis_nel = tis_newline,
    /// Padding char (instead of null).
    tis_pad_char, tis_pad = tis_pad_char,
    /// Delete #1 characters.
    tis_parm_dch, tis_dch = tis_parm_dch,
    /// Delete #1 lines.
    tis_parm_delete_line, tis_dl = tis_parm_delete_line,
    /// Down #1 lines.
    tis_parm_down_cursor, tis_cud = tis_parm_down_cursor,
    /// Insert #1 characters.
    tis_parm_ich, tis_ich = tis_parm_ich,
    /// Scroll forward #1 lines.
    tis_parm_index, tis_indn = tis_parm_index,
    /// Insert #1 lines.
    tis_parm_insert_line, tis_il = tis_parm_insert_line,
    /// Move #1 characters to the left.
    tis_parm_left_cursor, tis_cub = tis_parm_left_cursor,
    /// Move #1 characters to the right.
    tis_parm_right_cursor, tis_cuf = tis_parm_right_cursor,
    /// Scroll back #1 lines.
    tis_parm_rindex, tis_rin = tis_parm_rindex,
    /// Up #1 lines.
    tis_parm_up_cursor, tis_cuu = tis_parm_up_cursor,
    /// Program function key #1 to type string #2.
    tis_pkey_key, tis_pfkey = tis_pkey_key,
    /// Program function key #1 to execute string #2.
    tis_pkey_local, tis_pfloc = tis_pkey_local,
    /// Program function key #1 to transmit string #2.
    tis_pkey_xmit, tis_pfx = tis_pkey_xmit,
    /// Print contents of screen.
    tis_print_screen, tis_mc0 = tis_print_screen,
    /// Turn off printer.
    tis_prtr_off, tis_mc4 = tis_prtr_off,
    /// Turn on printer.
    tis_prtr_on, tis_mc5 = tis_prtr_on,
    /// Repeat char #1 #2 times.
    tis_repeat_char, tis_rep = tis_repeat_char,
    /// Reset string.
    tis_reset_1string, tis_rs1 = tis_reset_1string,
    /// Reset string.
    tis_reset_2string, tis_rs2 = tis_reset_2string,
    /// Reset string.
    tis_reset_3string, tis_rs3 = tis_reset_3string,
    /// Name of reset file.
    tis_reset_file, tis_rf = tis_reset_file,
    /// Restore cursor to position of last save_cursor.
    tis_restore_cursor, tis_rc = tis_restore_cursor,
    /// Vertical position #1 absolute.
    tis_row_address, tis_vpa = tis_row_address,
    /// Save current cursor position.
    tis_save_cursor, tis_sc = tis_save_cursor,
    /// Scroll text up.
    tis_scroll_forward, tis_ind = tis_scroll_forward,
    /// Scroll text down.
    tis_scroll_reverse, tis_ri = tis_scroll_reverse,
    /// Define video attributes #1-#9 (PG9).
    tis_set_attributes, tis_sgr = tis_set_attributes,
    /// Set a tab in every row, current columns.
    tis_set_tab, tis_hts = tis_set_tab,
    /// Current window is lines #1-#2 cols #3-#4.
    tis_set_window, tis_wind = tis_set_window,
    /// Tab to next 8-space hardware tab stop.
    tis_tab, tis_ht = tis_tab,
    /// Move to status line, column #1.
    tis_to_status_line, tis_tsl = tis_to_status_line,
    /// Underline char and move past it.
    tis_underline_char, tis_uc = tis_underline_char,
    /// Half a line up.
    tis_up_half_line, tis_hu = tis_up_half_line,
    /// Path name of program for initialization.
    tis_init_prog, tis_iprog = tis_init_prog,
    /// Upper left of keypad.
    tis_key_a1, tis_ka1 = tis_key_a1,
    /// Upper right of keypad.
    tis_key_a3, tis_ka3 = tis_key_a3,
    /// Center of keypad.
    tis_key_b2, tis_kb2 = tis_key_b2,
    /// Lower left of keypad.
    tis_key_c1, tis_kc1 = tis_key_c1,
    /// Lower right of keypad.
    tis_key_c3, tis_kc3 = tis_key_c3,
    /// Turn on printer for #1 bytes.
    tis_prtr_non, tis_mc5p = tis_prtr_non,
    /// Like ip but when in insert mode.
    tis_char_padding, tis_rmp = tis_char_padding,
    /// Graphics charset pairs, based on vt100.
    tis_acs_chars, tis_acsc = tis_acs_chars,
    /// Program label #1 to show string #2.
    tis_plab_norm, tis_pln = tis_plab_norm,
    /// Back-tab key.
    tis_key_btab, tis_kcbt = tis_key_btab,
    /// Turn on xon/xoff handshaking.
    tis_enter_xon_mode, tis_smxon = tis_enter_xon_mode,
    /// Turn off xon/xoff handshaking.
    tis_exit_xon_mode, tis_rmxon = tis_exit_xon_mode,
    /// Turn on automatic margins.
    tis_enter_am_mode, tis_smam = tis_enter_am_mode,
    /// Turn off automatic margins.
    tis_exit_am_mode, tis_rmam = tis_exit_am_mode,
    /// XON character.
    tis_xon_character, tis_xonc = tis_xon_character,
    /// XOFF character.
    tis_xoff_character, tis_xoffc = tis_xoff_character,
    /// Enable alternate char set.
    tis_ena_acs, tis_enacs = tis_ena_acs,
    /// Turn on soft labels.
    tis_label_on, tis_smln = tis_label_on,
    /// Turn off soft labels.
    tis_label_off, tis_rmln = tis_label_off,
    /// Begin key.
    tis_key_beg, tis_kbeg = tis_key_beg,
    /// Cancel key.
    tis_key_cancel, tis_kcan = tis_key_cancel,
    /// Close key.
    tis_key_close, tis_kclo = tis_key_close,
    /// Command key.
    tis_key_command, tis_kcmd = tis_key_command,
    /// Copy key.
    tis_key_copy, tis_kcpy = tis_key_copy,
    /// Create key.
    tis_key_create, tis_kcrt = tis_key_create,
    /// End key.
    tis_key_end, tis_kend = tis_key_end,
    /// Enter/send key.
    tis_key_enter, tis_kent = tis_key_enter,
    /// Exit key.
    tis_key_exit, tis_kext = tis_key_exit,
    /// Find key.
    tis_key_find, tis_kfnd = tis_key_find,
    /// Help key.
    tis_key_help, tis_khlp = tis_key_help,
    /// Mark key.
    tis_key_mark, tis_kmrk = tis_key_mark,
    /// Message key.
    tis_key_message, tis_kmsg = tis_key_message,
    /// Move key.
    tis_key_move, tis_kmov = tis_key_move,
    /// Next key.
    tis_key_next, tis_knxt = tis_key_next,
    /// Open key.
    tis_key_open, tis_kopn = tis_key_open,
    /// Options key.
    tis_key_options, tis_kopt = tis_key_options,
    /// Previous key.
    tis_key_previous, tis_kprv = tis_key_previous,
    /// Print key.
    tis_key_print, tis_kprt = tis_key_print,
    /// Redo key.
    tis_key_redo, tis_krdo = tis_key_redo,
    /// Reference key.
    tis_key_reference, tis_kref = tis_key_reference,
    /// Refresh key.
    tis_key_refresh, tis_krfr = tis_key_refresh,
    /// Replace key.
    tis_key_replace, tis_krpl = tis_key_replace,
    /// Restart key.
    tis_key_restart, tis_krst = tis_key_restart,
    /// Resume key.
    tis_key_resume, tis_kres = tis_key_resume,
    /// Save key.
    tis_key_save, tis_ksav = tis_key_save,
    /// Suspend key.
    tis_key_suspend, tis_kspd = tis_key_suspend,
    /// Undo key.
    tis_key_undo, tis_kund = tis_key_undo,
    /// Shifted begin key.
    tis_key_sbeg, tis_kBEG = tis_key_sbeg,
    /// Shifted cancel key.
    tis_key_scancel, tis_kCAN = tis_key_scancel,
    /// Shifted command key.
    tis_key_scommand, tis_kCMD = tis_key_scommand,
    /// Shifted copy key.
    tis_key_scopy, tis_kCPY = tis_key_scopy,
    /// Shifted create key.
    tis_key_screate, tis_kCRT = tis_key_screate,
    /// Shifted delete-character key.
    tis_key_sdc, tis_kDC = tis_key_sdc,
    /// Shifted delete-line key.
    tis_key_sdl, tis_kDL = tis_key_sdl,
    /// Select key.
    tis_key_select, tis_kslt = tis_key_select,
    /// Shifted end key.
    tis_key_send, tis_kEND = tis_key_send,
    /// Shifted clear-to-end-of-line key.
    tis_key_seol, tis_kEOL = tis_key_seol,
    /// Shifted exit key.
    tis_key_sexit, tis_kEXT = tis_key_sexit,
    /// Shifted find key.
    tis_key_sfind, tis_kFND = tis_key_sfind,
    /// Shifted help key.
    tis_key_shelp, tis_kHLP = tis_key_shelp,
    /// Shifted home key.
    tis_key_shome, tis_kHOM = tis_key_shome,
    /// Shifted insert-character key.
    tis_key_sic, tis_kIC = tis_key_sic,
    /// Shifted left-arrow key.
    tis_key_sleft, tis_kLFT = tis_key_sleft,
    /// Shifted message key.
    tis_key_smessage, tis_kMSG = tis_key_smessage,
    /// Shifted move key.
    tis_key_smove, tis_kMOV = tis_key_smove,
    /// Shifted next key.
    tis_key_snext, tis_kNXT = tis_key_snext,
    /// Shifted options key.
    tis_key_soptions, tis_kOPT = tis_key_soptions,
    /// Shifted previous key.
    tis_key_sprevious, tis_kPRV = tis_key_sprevious,
    /// Shifted print key.
    tis_key_sprint, tis_kPRT = tis_key_sprint,
    /// Shifted redo key.
    tis_key_sredo, tis_kRDO = tis_key_sredo,
    /// Shifted replace key.
    tis_key_sreplace, tis_kRPL = tis_key_sreplace,
    /// Shifted right-arrow key.
    tis_key_sright, tis_kRIT = tis_key_sright,
    /// Shifted resume key.
    tis_key_srsume, tis_kRES = tis_key_srsume,
    /// Shifted save key.
    tis_key_ssave, tis_kSAV = tis_key_ssave,
    /// Shifted suspend key.
    tis_key_ssuspend, tis_kSPD = tis_key_ssuspend,
    /// Shifted undo key.
    tis_key_sundo, tis_kUND = tis_key_sundo,
    /// Send next input char (for ptys).
    tis_req_for_input, tis_rfi = tis_req_for_input,
    /// F11 function key.
    tis_key_f11, tis_kf11 = tis_key_f11,
    /// F12 function key.
    tis_key_f12, tis_kf12 = tis_key_f12,
    /// F13 function key.
    tis_key_f13, tis_kf13 = tis_key_f13,
    /// F14 function key.
    tis_key_f14, tis_kf14 = tis_key_f14,
    /// F15 function key.
    tis_key_f15, tis_kf15 = tis_key_f15,
    /// F16 function key.
    tis_key_f16, tis_kf16 = tis_key_f16,
    /// F17 function key.
    tis_key_f17, tis_kf17 = tis_key_f17,
    /// F18 function key.
    tis_key_f18, tis_kf18 = tis_key_f18,
    /// F19 function key.
    tis_key_f19, tis_kf19 = tis_key_f19,
    /// F20 function key.
    tis_key_f20, tis_kf20 = tis_key_f20,
    /// F21 function key.
    tis_key_f21, tis_kf21 = tis_key_f21,
    /// F22 function key.
    tis_key_f22, tis_kf22 = tis_key_f22,
    /// F23 function key.
    tis_key_f23, tis_kf23 = tis_key_f23,
    /// F24 function key.
    tis_key_f24, tis_kf24 = tis_key_f24,
    /// F25 function key.
    tis_key_f25, tis_kf25 = tis_key_f25,
    /// F26 function key.
    tis_key_f26, tis_kf26 = tis_key_f26,
    /// F27 function key.
    tis_key_f27, tis_kf27 = tis_key_f27,
    /// F28 function key.
    tis_key_f28, tis_kf28 = tis_key_f28,
    /// F29 function key.
    tis_key_f29, tis_kf29 = tis_key_f29,
    /// F30 function key.
    tis_key_f30, tis_kf30 = tis_key_f30,
    /// F31 function key.
    tis_key_f31, tis_kf31 = tis_key_f31,
    /// F32 function key.
    tis_key_f32, tis_kf32 = tis_key_f32,
    /// F33 function key.
    tis_key_f33, tis_kf33 = tis_key_f33,
    /// F34 function key.
    tis_key_f34, tis_kf34 = tis_key_f34,
    /// F35 function key.
    tis_key_f35, tis_kf35 = tis_key_f35,
    /// F36 function key.
    tis_key_f36, tis_kf36 = tis_key_f36,
    /// F37 function key.
    tis_key_f37, tis_kf37 = tis_key_f37,
    /// F38 function key.
    tis_key_f38, tis_kf38 = tis_key_f38,
    /// F39 function key.
    tis_key_f39, tis_kf39 = tis_key_f39,
    /// F40 function key.
    tis_key_f40, tis_kf40 = tis_key_f40,
    /// F41 function key.
    tis_key_f41, tis_kf41 = tis_key_f41,
    /// F42 function key.
    tis_key_f42, tis_kf42 = tis_key_f42,
    /// F43 function key.
    tis_key_f43, tis_kf43 = tis_key_f43,
    /// F44 function key.
    tis_key_f44, tis_kf44 = tis_key_f44,
    /// F45 function key.
    tis_key_f45, tis_kf45 = tis_key_f45,
    /// F46 function key.
    tis_key_f46, tis_kf46 = tis_key_f46,
    /// F47 function key.
    tis_key_f47, tis_kf47 = tis_key_f47,
    /// F48 function key.
    tis_key_f48, tis_kf48 = tis_key_f48,
    /// F49 function key.
    tis_key_f49, tis_kf49 = tis_key_f49,
    /// F50 function key.
    tis_key_f50, tis_kf50 = tis_key_f50,
    /// F51 function key.
    tis_key_f51, tis_kf51 = tis_key_f51,
    /// F52 function key.
    tis_key_f52, tis_kf52 = tis_key_f52,
    /// F53 function key.
    tis_key_f53, tis_kf53 = tis_key_f53,
    /// F54 function key.
    tis_key_f54, tis_kf54 = tis_key_f54,
    /// F55 function key.
    tis_key_f55, tis_kf55 = tis_key_f55,
    /// F56 function key.
    tis_key_f56, tis_kf56 = tis_key_f56,
    /// F57 function key.
    tis_key_f57, tis_kf57 = tis_key_f57,
    /// F58 function key.
    tis_key_f58, tis_kf58 = tis_key_f58,
    /// F59 function key.
    tis_key_f59, tis_kf59 = tis_key_f59,
    /// F60 function key.
    tis_key_f60, tis_kf60 = tis_key_f60,
    /// F61 function key.
    tis_key_f61, tis_kf61 = tis_key_f61,
    /// F62 function key.
    tis_key_f62, tis_kf62 = tis_key_f62,
    /// F63 function key.
    tis_key_f63, tis_kf63 = tis_key_f63,
    /// Clear to beginning of line.
    tis_clr_bol, tis_el1 = tis_clr_bol,
    /// Clear right and left soft margins.
    tis_clear_margins, tis_mgc = tis_clear_margins,
    /// (ML is not in BSD termcap).
    tis_set_left_margin, tis_smgl = tis_set_left_margin,
    /// Set right soft margin at current column.
    tis_set_right_margin, tis_smgr = tis_set_right_margin,
    /// Label format.
    tis_label_format, tis_fln = tis_label_format,
    /// Set clock, #1 hrs #2 mins #3 secs.
    tis_set_clock, tis_sclk = tis_set_clock,
    /// Display clock.
    tis_display_clock, tis_dclk = tis_display_clock,
    /// Remove clock.
    tis_remove_clock, tis_rmclk = tis_remove_clock,
    /// Define a window #1 from #2,#3 to #4,#5.
    tis_create_window, tis_cwin = tis_create_window,
    /// Go to window #1.
    tis_goto_window, tis_wingo = tis_goto_window,
    /// Hang-up phone.
    tis_hangup, tis_hup = tis_hangup,
    /// Dial number #1.
    tis_dial_phone, tis_dial = tis_dial_phone,
    /// Dial number #1 without checking.
    tis_quick_dial, tis_qdial = tis_quick_dial,
    /// Select touch tone dialing.
    tis_tone_dialing, tis_tone = tis_tone_dialing,
    /// Select pulse dialing.
    tis_pulse_dialing, tis_pulse = tis_pulse_dialing,
    /// Flash switch hook.
    tis_flash_hook, tis_hook = tis_flash_hook,
    /// Pause for 2-3 seconds.
    tis_fixed_pause, tis_pause = tis_fixed_pause,
    /// Wait for dial-tone.
    tis_wait_tone, tis_wait = tis_wait_tone,
    /// User string #0.
    tis_user0, tis_u0 = tis_user0,
    /// User string #1.
    tis_user1, tis_u1 = tis_user1,
    /// User string #2.
    tis_user2, tis_u2 = tis_user2,
    /// User string #3.
    tis_user3, tis_u3 = tis_user3,
    /// User string #4.
    tis_user4, tis_u4 = tis_user4,
    /// User string #5.
    tis_user5, tis_u5 = tis_user5,
    /// User string #6.
    tis_user6, tis_u6 = tis_user6,
    /// User string #7.
    tis_user7, tis_u7 = tis_user7,
    /// User string #8.
    tis_user8, tis_u8 = tis_user8,
    /// User string #9.
    tis_user9, tis_u9 = tis_user9,
    /// Set default pair to its original value.
    tis_orig_pair, tis_op = tis_orig_pair,
    /// Set all color pairs to the original ones.
    tis_orig_colors, tis_oc = tis_orig_colors,
    /// Initialize color #1 to (#2,#3,#4).
    tis_initialize_color, tis_initc = tis_initialize_color,
    /// Initialize color pair #1 to fg=(#2,#3,#4), bg=(#5,#6,#7).
    tis_initialize_pair, tis_initp = tis_initialize_pair,
    /// Set current color pair to #1.
    tis_set_color_pair, tis_scp = tis_set_color_pair,
    /// Set foreground color #1.
    tis_set_foreground, tis_setf = tis_set_foreground,
    /// Set background color #1.
    tis_set_background, tis_setb = tis_set_background,
    /// Change number of characters per inch to #1.
    tis_change_char_pitch, tis_cpi = tis_change_char_pitch,
    /// Change number of lines per inch to #1.
    tis_change_line_pitch, tis_lpi = tis_change_line_pitch,
    /// Change horizontal resolution to #1.
    tis_change_res_horz, tis_chr = tis_change_res_horz,
    /// Change vertical resolution to #1.
    tis_change_res_vert, tis_cvr = tis_change_res_vert,
    /// Define a character #1, #2 dots wide, descender #3.
    tis_define_char, tis_defc = tis_define_char,
    /// Enter double-wide mode.
    tis_enter_doublewide_mode, tis_swidm = tis_enter_doublewide_mode,
    /// Enter draft-quality mode.
    tis_enter_draft_quality, tis_sdrfq = tis_enter_draft_quality,
    /// Enter italic mode.
    tis_enter_italics_mode, tis_sitm = tis_enter_italics_mode,
    /// Start leftward carriage motion.
    tis_enter_leftward_mode, tis_slm = tis_enter_leftward_mode,
    /// Start micro-motion mode.
    tis_enter_micro_mode, tis_smicm = tis_enter_micro_mode,
    /// Enter NLQ mode.
    tis_enter_near_letter_quality, tis_snlq = tis_enter_near_letter_quality,
    /// Enter normal-quality mode.
    tis_enter_normal_quality, tis_snrmq = tis_enter_normal_quality,
    /// Enter shadow-print mode.
    tis_enter_shadow_mode, tis_sshm = tis_enter_shadow_mode,
    /// Enter subscript mode.
    tis_enter_subscript_mode, tis_ssubm = tis_enter_subscript_mode,
    /// Enter superscript mode.
    tis_enter_superscript_mode, tis_ssupm = tis_enter_superscript_mode,
    /// Start upward carriage motion.
    tis_enter_upward_mode, tis_sum = tis_enter_upward_mode,
    /// End double-wide mode.
    tis_exit_doublewide_mode, tis_rwidm = tis_exit_doublewide_mode,
    /// End italic mode.
    tis_exit_italics_mode, tis_ritm = tis_exit_italics_mode,
    /// End left-motion mode.
    tis_exit_leftward_mode, tis_rlm = tis_exit_leftward_mode,
    /// End micro-motion mode.
    tis_exit_micro_mode, tis_rmicm = tis_exit_micro_mode,
    /// End shadow-print mode.
    tis_exit_shadow_mode, tis_rshm = tis_exit_shadow_mode,
    /// End subscript mode.
    tis_exit_subscript_mode, tis_rsubm = tis_exit_subscript_mode,
    /// End superscript mode.
    tis_exit_superscript_mode, tis_rsupm = tis_exit_superscript_mode,
    /// End reverse character motion.
    tis_exit_upward_mode, tis_rum = tis_exit_upward_mode,
    /// Like column_address in micro mode.
    tis_micro_column_address, tis_mhpa = tis_micro_column_address,
    /// Like cursor_down in micro mode.
    tis_micro_down, tis_mcud1 = tis_micro_down,
    /// Like cursor_left in micro mode.
    tis_micro_left, tis_mcub1 = tis_micro_left,
    /// Like cursor_right in micro mode.
    tis_micro_right, tis_mcuf1 = tis_micro_right,
    /// Like row_address #1 in micro mode.
    tis_micro_row_address, tis_mvpa = tis_micro_row_address,
    /// Like cursor_up in micro mode.
    tis_micro_up, tis_mcuu1 = tis_micro_up,
    /// Match software bits to print-head pins.
    tis_order_of_pins, tis_porder = tis_order_of_pins,
    /// Like parm_down_cursor in micro mode.
    tis_parm_down_micro, tis_mcud = tis_parm_down_micro,
    /// Like parm_left_cursor in micro mode.
    tis_parm_left_micro, tis_mcub = tis_parm_left_micro,
    /// Like parm_right_cursor in micro mode.
    tis_parm_right_micro, tis_mcuf = tis_parm_right_micro,
    /// Like parm_up_cursor in micro mode.
    tis_parm_up_micro, tis_mcuu = tis_parm_up_micro,
    /// Select character set, #1.
    tis_select_char_set, tis_scs = tis_select_char_set,
    /// Set bottom margin at current line.
    tis_set_bottom_margin, tis_smgb = tis_set_bottom_margin,
    /// Set bottom margin at line #1 or (if smgtp is not given) #2 lines from bottom.
    tis_set_bottom_margin_parm, tis_smgbp = tis_set_bottom_margin_parm,
    /// Set left (right) margin at column #1.
    tis_set_left_margin_parm, tis_smglp = tis_set_left_margin_parm,
    /// Set right margin at column #1.
    tis_set_right_margin_parm, tis_smgrp = tis_set_right_margin_parm,
    /// Set top margin at current line.
    tis_set_top_margin, tis_smgt = tis_set_top_margin,
    /// Set top (bottom) margin at row #1.
    tis_set_top_margin_parm, tis_smgtp = tis_set_top_margin_parm,
    /// Start printing bit image graphics.
    tis_start_bit_image, tis_sbim = tis_start_bit_image,
    /// Start character set definition #1, with #2 characters in the set.
    tis_start_char_set_def, tis_scsd = tis_start_char_set_def,
    /// Stop printing bit image graphics.
    tis_stop_bit_image, tis_rbim = tis_stop_bit_image,
    /// End definition of character set #1.
    tis_stop_char_set_def, tis_rcsd = tis_stop_char_set_def,
    /// List of subscriptable characters.
    tis_subscript_characters, tis_subcs = tis_subscript_characters,
    /// List of superscriptable characters.
    tis_superscript_characters, tis_supcs = tis_superscript_characters,
    /// Printing any of these characters causes CR.
    tis_these_cause_cr, tis_docr = tis_these_cause_cr,
    /// No motion for subsequent character.
    tis_zero_motion, tis_zerom = tis_zero_motion,
    /// Produce #1'th item from list of character set names.
    tis_char_set_names, tis_csnm = tis_char_set_names,
    /// Mouse event has occurred.
    tis_key_mouse, tis_kmous = tis_key_mouse,
    /// Mouse status information.
    tis_mouse_info, tis_minfo = tis_mouse_info,
    /// Request mouse position.
    tis_req_mouse_pos, tis_reqmp = tis_req_mouse_pos,
    /// Curses should get button events, parameter #1 not documented.
    tis_get_mouse, tis_getm = tis_get_mouse,
    /// Set foreground color to #1, using ANSI escape.
    tis_set_a_foreground, tis_setaf = tis_set_a_foreground,
    /// Set background color to #1, using ANSI escape.
    tis_set_a_background, tis_setab = tis_set_a_background,
    /// Program function key #1 to type string #2 and show string #3.
    tis_pkey_plab, tis_pfxl = tis_pkey_plab,
    /// Indicate language/codeset support.
    tis_device_type, tis_devt = tis_device_type,
    /// Init sequence for multiple codesets.
    tis_code_set_init, tis_csin = tis_code_set_init,
    /// Shift to codeset 0 (EUC set 0, ASCII).
    tis_set0_des_seq, tis_s0ds = tis_set0_des_seq,
    /// Shift to codeset 1.
    tis_set1_des_seq, tis_s1ds = tis_set1_des_seq,
    /// Shift to codeset 2.
    tis_set2_des_seq, tis_s2ds = tis_set2_des_seq,
    /// Shift to codeset 3.
    tis_set3_des_seq, tis_s3ds = tis_set3_des_seq,
    /// Set both left and right margins to #1, #2. (ML is not in BSD termcap).
    tis_set_lr_margin, tis_smglr = tis_set_lr_margin,
    /// Sets both top and bottom margins to #1, #2.
    tis_set_tb_margin, tis_smgtb = tis_set_tb_margin,
    /// Repeat bit image cell #1 #2 times.
    tis_bit_image_repeat, tis_birep = tis_bit_image_repeat,
    /// Move to next row of the bit image.
    tis_bit_image_newline, tis_binel = tis_bit_image_newline,
    /// Move to beginning of same row.
    tis_bit_image_carriage_return, tis_bicr = tis_bit_image_carriage_return,
    /// Give name for color #1.
    tis_color_names, tis_colornm = tis_color_names,
    /// Define rectangular bit image region.
    tis_define_bit_image_region, tis_defbi = tis_define_bit_image_region,
    /// End a bit-image region.
    tis_end_bit_image_region, tis_endbi = tis_end_bit_image_region,
    /// Change to ribbon color #1.
    tis_set_color_band, tis_setcolor = tis_set_color_band,
    /// Set page length to #1 lines.
    tis_set_page_length, tis_slines = tis_set_page_length,
    /// Display PC character #1.
    tis_display_pc_char, tis_dispc = tis_display_pc_char,
    /// Enter PC character display mode.
    tis_enter_pc_charset_mode, tis_smpch = tis_enter_pc_charset_mode,
    /// Exit PC character display mode.
    tis_exit_pc_charset_mode, tis_rmpch = tis_exit_pc_charset_mode,
    /// Enter PC scancode mode.
    tis_enter_scancode_mode, tis_smsc = tis_enter_scancode_mode,
    /// Exit PC scancode mode.
    tis_exit_scancode_mode, tis_rmsc = tis_exit_scancode_mode,
    /// PC terminal options.
    tis_pc_term_options, tis_pctrm = tis_pc_term_options,
    /// Escape for scancode emulation.
    tis_scancode_escape, tis_scesc = tis_scancode_escape,
    /// Alternate escape for scancode emulation.
    tis_alt_scancode_esc, tis_scesa = tis_alt_scancode_esc,
    /// Enter horizontal highlight mode.
    tis_enter_horizontal_hl_mode, tis_ehhlm = tis_enter_horizontal_hl_mode,
    /// Enter left highlight mode.
    tis_enter_left_hl_mode, tis_elhlm = tis_enter_left_hl_mode,
    /// Enter low highlight mode.
    tis_enter_low_hl_mode, tis_elohlm = tis_enter_low_hl_mode,
    /// Enter right highlight mode.
    tis_enter_right_hl_mode, tis_erhlm = tis_enter_right_hl_mode,
    /// Enter top highlight mode.
    tis_enter_top_hl_mode, tis_ethlm = tis_enter_top_hl_mode,
    /// Enter vertical highlight mode.
    tis_enter_vertical_hl_mode, tis_evhlm = tis_enter_vertical_hl_mode,
    /// Define second set of video attributes #1-#6.
    tis_set_a_attributes, tis_sgr1 = tis_set_a_attributes,
    /// Set page length to #1 hundredth of an inch (some implementations use sL for termcap).
    tis_set_pglen_inch, tis_slength = tis_set_pglen_inch,
    tis_n,
} terminfo_string;

bool terminfo_getb(
    const terminfo*,
    terminfo_bool key);

i32 terminfo_getn(
    const terminfo*,
    terminfo_num key);

const char* terminfo_gets(
    const terminfo*,
    terminfo_string key);

#endif
