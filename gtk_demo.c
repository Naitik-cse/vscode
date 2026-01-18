#include <gtk/gtk.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// --- CONFIGURATION ---
#define DATA_FILE "users.txt"
#define TIMEOUT_SECONDS 5
#define ANIMATION_SPEED_MS 50   
#define ANIMATION_DURATION 20   
#define XP_PER_WIN 50
#define XP_PER_DRAW 10
#define XP_PER_LOSS 5

// --- STATE DEFINITIONS ---
typedef enum { MODE_QUICK, MODE_SERIES, MODE_SURVIVAL, MODE_PVP } GameMode;

typedef struct {
    char username[50];
    char password[50];
    int games_played;
    int wins;
    int losses;
    int draws;
    int high_score_survival;
    // New RPG Stats
    int xp;
    int level;
    // AI Memory
    int rocks_played;
    int papers_played;
    int scissors_played;
    int lizards_played;
    int spocks_played;
} Player;

// --- GLOBAL VARIABLES ---
Player currentUser;
int isLoggedIn = 0;
int isGuest = 0;
int god_mode = 0;
GameMode current_mode = MODE_QUICK;
int isRPSLS = 0;
int isTimeAttack = 0;
guint timer_id = 0;
guint anim_id = 0;
int time_remaining = TIMEOUT_SECONDS;
int anim_count = 0;
int pending_pChoice = 0; 
int pending_cChoice = 0;

// Game State
int series_target = 3;
int series_p_wins = 0;
int series_c_wins = 0;
int survival_streak = 0;
int pvp_p1_move = 0;

// --- WIDGETS ---
GtkWidget *main_window, *stack;
GtkWidget *entry_user, *entry_pass;
GtkWidget *lbl_result, *lbl_stats_mini, *lbl_mode_info, *lbl_ai_thought;
GtkWidget *progress_bar;
GtkWidget *combo_mode, *combo_series;
GtkWidget *check_variant, *check_timer;
GtkWidget *btn_rock, *btn_paper, *btn_scissors, *btn_lizard, *btn_spock;
GtkWidget *box_game_bg; 
GtkWidget *lbl_level_info, *lbl_battle_log;

// --- UTILS ---
void add_class(GtkWidget *widget, const char *class_name) {
    GtkStyleContext *context = gtk_widget_get_style_context(widget);
    gtk_style_context_add_class(context, class_name);
}

void remove_class(GtkWidget *widget, const char *class_name) {
    GtkStyleContext *context = gtk_widget_get_style_context(widget);
    gtk_style_context_remove_class(context, class_name);
}

// --- BATTLE LOG SYSTEM ---
char battle_history[5][100]; // Store last 5 moves
void add_log_entry(const char *entry) {
    // Shift logs
    for(int i=4; i>0; i--) {
        strcpy(battle_history[i], battle_history[i-1]);
    }
    strcpy(battle_history[0], entry);
    
    // Update Label
    char buffer[1024] = "<b>📜 BATTLE LOG</b>\n\n";
    for(int i=0; i<5; i++) {
        if(strlen(battle_history[i]) > 0) {
            char line[150];
            // Fade effect for older logs using alpha logic (simulated by color)
            const char *color = (i==0) ? "#ffffff" : (i==1) ? "#cccccc" : (i==2) ? "#999999" : "#666666";
            sprintf(line, "<span color='%s' size='small'>%s</span>\n", color, battle_history[i]);
            strcat(buffer, line);
        }
    }
    gtk_label_set_markup(GTK_LABEL(lbl_battle_log), buffer);
}

// --- LEVELING SYSTEM ---
void check_level_up() {
    int required_xp = currentUser.level * 100;
    if (currentUser.xp >= required_xp) {
        currentUser.xp -= required_xp;
        currentUser.level++;
        add_log_entry("🌟 <b>LEVEL UP!</b> You are stronger.");
    }
    
    char buf[256];
    sprintf(buf, "<span font='12' color='#ffd700'>LVL %d</span> | <span font='10'>XP: %d/%d</span>", 
            currentUser.level, currentUser.xp, currentUser.level*100);
    gtk_label_set_markup(GTK_LABEL(lbl_level_info), buf);
}

// --- FILE I/O ---
void save_user_stats() {
    if (isGuest) return;
    FILE *fp = fopen(DATA_FILE, "r");
    Player users[100];
    int count = 0, found = 0;
    if (fp) {
        while (count < 100 && fscanf(fp, "%s %s %d %d %d %d %d %d %d %d %d %d %d %d", 
               users[count].username, users[count].password, 
               &users[count].games_played, &users[count].wins, &users[count].losses, 
               &users[count].draws, &users[count].high_score_survival,
               &users[count].rocks_played, &users[count].papers_played, &users[count].scissors_played,
               &users[count].lizards_played, &users[count].spocks_played,
               &users[count].xp, &users[count].level) != EOF) {
            if (strcmp(users[count].username, currentUser.username) == 0) {
                users[count] = currentUser; found = 1;
            }
            count++;
        }
        fclose(fp);
    }
    fp = fopen(DATA_FILE, "w");
    if (!found && count < 100) { users[count] = currentUser; count++; }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s %s %d %d %d %d %d %d %d %d %d %d %d %d\n", 
                users[i].username, users[i].password, 
                users[i].games_played, users[i].wins, users[i].losses, 
                users[i].draws, users[i].high_score_survival,
                users[i].rocks_played, users[i].papers_played, users[i].scissors_played,
                users[i].lizards_played, users[i].spocks_played,
                users[i].xp, users[i].level);
    }
    fclose(fp);
}

// --- AI & LOGIC ---
int determine_winner(int p1, int p2) {
    if (p1 == p2) return 0;
    int p1Wins = 0;
    switch(p1) {
        case 1: if (p2 == 3 || p2 == 4) p1Wins = 1; break;
        case 2: if (p2 == 1 || p2 == 5) p1Wins = 1; break;
        case 3: if (p2 == 2 || p2 == 4) p1Wins = 1; break;
        case 4: if (p2 == 5 || p2 == 2) p1Wins = 1; break;
        case 5: if (p2 == 3 || p2 == 1) p1Wins = 1; break;
    }
    return p1Wins ? 1 : 2;
}

int get_ai_move(int limit, int player_move) {
    if (god_mode) {
        gtk_label_set_text(GTK_LABEL(lbl_ai_thought), "AI: SYSTEM OVERRIDE DETECTED");
        switch (player_move) {
            case 1: return 3; 
            case 2: return 1; 
            case 3: return 2; 
            case 4: return 2; 
            case 5: return 1; 
        }
    }

    // AI Logic Visualization
    char thought[100];
    int max = currentUser.rocks_played;
    int predicted = 1;
    if (currentUser.papers_played > max) { max = currentUser.papers_played; predicted = 2; }
    if (currentUser.scissors_played > max) { max = currentUser.scissors_played; predicted = 3; }
    if (limit > 3) {
        if (currentUser.lizards_played > max) { max = currentUser.lizards_played; predicted = 4; }
        if (currentUser.spocks_played > max) { max = currentUser.spocks_played; predicted = 5; }
    }

    if ((rand() % 100) < 30) {
        sprintf(thought, "AI: Calculating random vector...");
        gtk_label_set_text(GTK_LABEL(lbl_ai_thought), thought);
        return (rand() % limit) + 1;
    }

    sprintf(thought, "AI: Countering %s probability...", 
        predicted==1?"Rock":predicted==2?"Paper":predicted==3?"Scissors":predicted==4?"Lizard":"Spock");
    gtk_label_set_text(GTK_LABEL(lbl_ai_thought), thought);

    int counter = 1;
    switch (predicted) {
        case 1: counter = 2; break; 
        case 2: counter = 3; break; 
        case 3: counter = 1; break; 
        case 4: counter = 1; break; 
        case 5: counter = 4; break; 
    }
    return counter;
}

// --- VISUAL FX ---
void flash_background(const char *color_class) {
    GtkStyleContext *context = gtk_widget_get_style_context(box_game_bg);
    remove_class(box_game_bg, "bg-win");
    remove_class(box_game_bg, "bg-lose");
    remove_class(box_game_bg, "bg-draw");
    if (color_class) add_class(box_game_bg, color_class);
}

// --- UI UPDATERS ---
void update_mini_stats() {
    char buffer[256];
    sprintf(buffer, "<span size='large'>👤 <b>%s</b></span>   <span size='large' color='#00ff00'>W: %d</span>   <span size='large' color='#ff0000'>L: %d</span>", 
            currentUser.username, currentUser.wins, currentUser.losses);
    gtk_label_set_markup(GTK_LABEL(lbl_stats_mini), buffer);
    check_level_up();
}

void update_mode_info() {
    char buffer[256];
    if (god_mode) sprintf(buffer, "<span size='xx-large' weight='heavy' color='#ffd700'>⚠️ GOD MODE ⚠️</span>");
    else if (current_mode == MODE_SERIES) sprintf(buffer, "<span size='large' color='#00d2ff'>TOURNAMENT: ROUND %d</span>", series_p_wins + series_c_wins + 1);
    else if (current_mode == MODE_SURVIVAL) sprintf(buffer, "<span size='large' color='#ff9900'>🔥 STREAK: %d</span>", survival_streak);
    else sprintf(buffer, "<span size='large'>QUICK MATCH</span>");
    gtk_label_set_markup(GTK_LABEL(lbl_mode_info), buffer);
}

void set_buttons_sensitive(gboolean sensitive) {
    gtk_widget_set_sensitive(btn_rock, sensitive);
    gtk_widget_set_sensitive(btn_paper, sensitive);
    gtk_widget_set_sensitive(btn_scissors, sensitive);
    gtk_widget_set_sensitive(btn_lizard, sensitive);
    gtk_widget_set_sensitive(btn_spock, sensitive);
}

// --- ANIMATION & RESULTS ---
void finalize_round_result() {
    int result = determine_winner(pending_pChoice, pending_cChoice);
    const char *moves[] = {"?", "🪨", "📄", "✂️", "🦎", "🖖"};
    char res_text[1024];
    char log_text[100];

    if (result == 0) {
        flash_background("bg-draw");
        sprintf(res_text, "<span font='60' weight='heavy' foreground='#ffd700'>DRAW</span>");
        currentUser.draws++;
        currentUser.xp += XP_PER_DRAW;
        sprintf(log_text, "🤝 Draw: %s vs %s (+%d XP)", moves[pending_pChoice], moves[pending_cChoice], XP_PER_DRAW);
    } else if (result == 1) {
        flash_background("bg-win");
        sprintf(res_text, "<span font='60' weight='heavy' foreground='#00ff00'>VICTORY</span>");
        currentUser.wins++;
        currentUser.xp += XP_PER_WIN;
        sprintf(log_text, "🏆 Win: %s beats %s (+%d XP)", moves[pending_pChoice], moves[pending_cChoice], XP_PER_WIN);
    } else {
        flash_background("bg-lose");
        sprintf(res_text, "<span font='60' weight='heavy' foreground='#ff0000'>DEFEAT</span>");
        currentUser.losses++;
        currentUser.xp += XP_PER_LOSS;
        sprintf(log_text, "💀 Lost: %s vs %s (+%d XP)", moves[pending_pChoice], moves[pending_cChoice], XP_PER_LOSS);
    }
    currentUser.games_played++;
    add_log_entry(log_text);

    // AI Learning
    switch(pending_pChoice) {
        case 1: currentUser.rocks_played++; break;
        case 2: currentUser.papers_played++; break;
        case 3: currentUser.scissors_played++; break;
        case 4: currentUser.lizards_played++; break;
        case 5: currentUser.spocks_played++; break;
    }

    if (current_mode == MODE_SURVIVAL) {
        if (result == 1) {
            survival_streak++;
            if (survival_streak > currentUser.high_score_survival) currentUser.high_score_survival = survival_streak;
        } else if (result == 2) survival_streak = 0;
    } else if (current_mode == MODE_SERIES) {
        if (result == 1) series_p_wins++;
        if (result == 2) series_c_wins++;
        int needed = (series_target / 2) + 1;
        if (series_p_wins == needed) {
            sprintf(res_text, "<span font='50' weight='heavy' foreground='#00ff00'>SERIES WON!</span>");
            add_log_entry("🏅 <b>TOURNAMENT CHAMPION</b>");
            series_p_wins = 0; series_c_wins = 0;
        } else if (series_c_wins == needed) {
            sprintf(res_text, "<span font='50' weight='heavy' foreground='#ff0000'>SERIES LOST</span>");
            add_log_entry("☠️ <b>ELIMINATED</b>");
            series_p_wins = 0; series_c_wins = 0;
        }
    }

    gtk_label_set_markup(GTK_LABEL(lbl_result), res_text);
    save_user_stats();
    update_mini_stats();
    update_mode_info();
    
    set_buttons_sensitive(TRUE);
}

gboolean on_animation_frame(gpointer data) {
    anim_count++;
    const char *random_moves[] = {"🪨", "📄", "✂️", "🦎", "🖖"};
    int r1 = rand() % (isRPSLS ? 5 : 3);
    int r2 = rand() % (isRPSLS ? 5 : 3);
    
    char buffer[512];
    sprintf(buffer, "<span font='40' weight='bold' foreground='#888'>PROCESSING...</span>\n<span font='80'>%s   %s</span>", random_moves[r1], random_moves[r2]);
    gtk_label_set_markup(GTK_LABEL(lbl_result), buffer);

    if (anim_count >= ANIMATION_DURATION) {
        finalize_round_result();
        anim_id = 0;
        return FALSE;
    }
    return TRUE;
}

void trigger_animation(int pChoice, int cChoice) {
    set_buttons_sensitive(FALSE);
    if (timer_id > 0) g_source_remove(timer_id);
    pending_pChoice = pChoice;
    pending_cChoice = cChoice;
    anim_count = 0;
    anim_id = g_timeout_add(ANIMATION_SPEED_MS, on_animation_frame, NULL);
}

void on_move_clicked(GtkWidget *widget, gpointer data) {
    int pChoice = GPOINTER_TO_INT(data);
    if (current_mode == MODE_PVP) {
        if (pvp_p1_move == 0) {
            pvp_p1_move = pChoice;
            gtk_label_set_markup(GTK_LABEL(lbl_result), "<span font='30' foreground='#00d2ff'>P1 LOCKED</span>");
            update_mode_info();
        } else {
            int p1 = pvp_p1_move;
            int p2 = pChoice;
            int res = determine_winner(p1, p2);
            const char *moves[] = {"?", "🪨", "📄", "✂️", "🦎", "🖖"};
            char buffer[512];
            char log[100];
            if (res == 1) { 
                sprintf(buffer, "<span font='30' foreground='#00ff00'>P1 WINS!</span>\n%s vs %s", moves[p1], moves[p2]); 
                flash_background("bg-win"); 
                sprintf(log, "P1 Wins (%s vs %s)", moves[p1], moves[p2]);
            }
            else if (res == 2) { 
                sprintf(buffer, "<span font='30' foreground='#ff00ff'>P2 WINS!</span>\n%s vs %s", moves[p1], moves[p2]); 
                flash_background("bg-lose"); 
                sprintf(log, "P2 Wins (%s vs %s)", moves[p1], moves[p2]);
            }
            else { 
                sprintf(buffer, "<span font='30' foreground='#ffff00'>DRAW!</span>\nBoth chose %s", moves[p1]); 
                flash_background("bg-draw"); 
                sprintf(log, "Draw (%s)", moves[p1]);
            }
            gtk_label_set_markup(GTK_LABEL(lbl_result), buffer);
            add_log_entry(log);
            pvp_p1_move = 0;
            update_mode_info();
        }
        return;
    }
    int limit = isRPSLS ? 5 : 3;
    int cChoice = get_ai_move(limit, pChoice);
    trigger_animation(pChoice, cChoice);
}

// --- CALLBACKS ---
void on_mode_changed(GtkComboBox *widget, gpointer data) {
    int id = gtk_combo_box_get_active(widget);
    current_mode = (GameMode)id;
    series_p_wins = 0; series_c_wins = 0; survival_streak = 0;
    update_mode_info();
    if (current_mode == MODE_SERIES) gtk_widget_show(combo_series); else gtk_widget_hide(combo_series);
}
void on_series_changed(GtkComboBox *widget, gpointer data) {
    int id = gtk_combo_box_get_active(widget);
    series_target = (id == 0) ? 3 : (id == 1 ? 5 : 7);
    series_p_wins = 0; series_c_wins = 0;
    update_mode_info();
}
void on_toggle_variant(GtkToggleButton *btn, gpointer data) {
    isRPSLS = gtk_toggle_button_get_active(btn);
    if (isRPSLS) { gtk_widget_show(btn_lizard); gtk_widget_show(btn_spock); }
    else { gtk_widget_hide(btn_lizard); gtk_widget_hide(btn_spock); }
}
void on_login(GtkWidget *widget, gpointer data) {
    const char *u = gtk_entry_get_text(GTK_ENTRY(entry_user));
    const char *p = gtk_entry_get_text(GTK_ENTRY(entry_pass));
    FILE *fp = fopen(DATA_FILE, "r");
    if (!fp) {
        strcpy(currentUser.username, u); strcpy(currentUser.password, p);
        currentUser.games_played=0; currentUser.wins=0; currentUser.losses=0;
        currentUser.rocks_played=0; currentUser.level=1; currentUser.xp=0;
        save_user_stats();
    } else {
        Player temp; int found = 0;
        while (fscanf(fp, "%s %s %d %d %d %d %d %d %d %d %d %d %d %d", temp.username, temp.password, 
               &temp.games_played, &temp.wins, &temp.losses, &temp.draws, &temp.high_score_survival,
               &temp.rocks_played, &temp.papers_played, &temp.scissors_played, &temp.lizards_played, &temp.spocks_played,
               &temp.xp, &temp.level) != EOF) {
            if (strcmp(temp.username, u) == 0 && strcmp(temp.password, p) == 0) {
                currentUser = temp; found = 1; break;
            }
        }
        fclose(fp);
        if (!found) {
            strcpy(currentUser.username, u); strcpy(currentUser.password, p);
            currentUser.games_played=0; currentUser.wins=0; currentUser.losses=0;
            currentUser.level=1; currentUser.xp=0;
            save_user_stats();
        }
    }
    isLoggedIn=1; isGuest=0;
    gtk_stack_set_visible_child_name(GTK_STACK(stack), "game_screen");
    update_mini_stats();
    for(int i=0;i<5;i++) strcpy(battle_history[i],""); // Clear log
    add_log_entry("<i>Welcome to the Arena.</i>");
}
void on_guest(GtkWidget *widget, gpointer data) {
    isGuest=1; strcpy(currentUser.username, "Guest");
    currentUser.games_played=0; currentUser.wins=0; currentUser.level=1;
    gtk_stack_set_visible_child_name(GTK_STACK(stack), "game_screen");
    update_mini_stats();
}
void on_logout(GtkWidget *widget, gpointer data) {
    isLoggedIn=0; isGuest=0;
    gtk_stack_set_visible_child_name(GTK_STACK(stack), "login_screen");
    gtk_entry_set_text(GTK_ENTRY(entry_user), ""); gtk_entry_set_text(GTK_ENTRY(entry_pass), "");
}

// --- KEYBOARD ---
gboolean on_key_press(GtkWidget *widget, GdkEventKey *event, gpointer user_data) {
    if (event->keyval == GDK_KEY_g || event->keyval == GDK_KEY_G) {
        god_mode = !god_mode; update_mode_info(); return TRUE;
    }
    return FALSE;
}

// --- MAIN SETUP ---
int main(int argc, char *argv[]) {
    srand(time(0));
    gtk_init(&argc, &argv);

    // --- NEON GLASS CSS STYLING ---
    GtkCssProvider *provider = gtk_css_provider_new();
    const char *css = 
    "window { background-color: #050505; font-family: 'Helvetica Neue', Sans; color: #eee; }"
    "entry { background-color: rgba(255,255,255,0.1); color: white; border: 1px solid rgba(255,255,255,0.2); border-radius: 8px; padding: 12px; }"
    
    ".bg-win { background-color: #0f2e1a; transition: background-color 0.3s; }"
    ".bg-lose { background-color: #381212; transition: background-color 0.3s; }"
    ".bg-draw { background-color: #302603; transition: background-color 0.3s; }"

    // Glass Panels
    ".glass-panel { background-color: rgba(255,255,255,0.05); border: 1px solid rgba(255,255,255,0.1); border-radius: 12px; padding: 15px; }"
    ".log-panel { background-color: rgba(0,0,0,0.3); border-radius: 8px; padding: 10px; }"

    // Buttons
    "button { background-color: rgba(255,255,255,0.08); color: white; border-radius: 10px; border: none; font-weight: bold; transition: all 100ms; }"
    "button:hover { background-color: rgba(255,255,255,0.15); box-shadow: 0 0 10px rgba(255,255,255,0.1); }"
    ".login-btn { background-color: #007bff; color: white; font-size: 18px; }"
    ".move-btn { font-size: 35px; background-color: rgba(255,255,255,0.05); border: 1px solid rgba(255,255,255,0.1); }"
    ".move-btn:hover { background-color: rgba(255,255,255,0.1); border-color: #00d2ff; box-shadow: 0 0 15px #00d2ff; }"
    
    "progress_bar trough { border-radius: 4px; background-color: #222; min-height: 8px; }"
    "progress_bar progress { border-radius: 4px; background-color: #00d2ff; }";

    gtk_css_provider_load_from_data(provider, css, -1, NULL);
    gtk_style_context_add_provider_for_screen(gdk_screen_get_default(), GTK_STYLE_PROVIDER(provider), 800);

    main_window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(main_window), "CodeRed: Neon Glass");
    gtk_window_set_default_size(GTK_WINDOW(main_window), 850, 750); // Wider for log
    g_signal_connect(main_window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    g_signal_connect(main_window, "key-press-event", G_CALLBACK(on_key_press), NULL);
    
    stack = gtk_stack_new();
    gtk_container_add(GTK_CONTAINER(main_window), stack);

    // --- SCREEN 1: LOGIN ---
    GtkWidget *box_login_center = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_halign(box_login_center, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(box_login_center, GTK_ALIGN_CENTER);

    GtkWidget *login_card = gtk_box_new(GTK_ORIENTATION_VERTICAL, 20);
    add_class(login_card, "glass-panel");
    gtk_widget_set_size_request(login_card, 400, -1);

    GtkWidget *lbl_title = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(lbl_title), 
        "<span font='50' weight='heavy' foreground='#ff0000'>CodeRed</span>\n"
        "<span font='18' letter_spacing='3000' foreground='#00d2ff'>NEON GLASS</span>");
    
    entry_user = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_user), "PLAYER ID");
    entry_pass = gtk_entry_new(); gtk_entry_set_placeholder_text(GTK_ENTRY(entry_pass), "PASSWORD"); gtk_entry_set_visibility(GTK_ENTRY(entry_pass), FALSE);
    btn_login_submit = gtk_button_new_with_label("JACK IN"); add_class(btn_login_submit, "login-btn");
    g_signal_connect(btn_login_submit, "clicked", G_CALLBACK(on_login), NULL);
    btn_guest_submit = gtk_button_new_with_label("GUEST ACCESS");
    g_signal_connect(btn_guest_submit, "clicked", G_CALLBACK(on_guest), NULL);

    gtk_box_pack_start(GTK_BOX(login_card), lbl_title, FALSE,FALSE,20);
    gtk_box_pack_start(GTK_BOX(login_card), entry_user, FALSE,FALSE,0);
    gtk_box_pack_start(GTK_BOX(login_card), entry_pass, FALSE,FALSE,0);
    gtk_box_pack_start(GTK_BOX(login_card), btn_login_submit, FALSE,FALSE,15);
    gtk_box_pack_start(GTK_BOX(login_card), btn_guest_submit, FALSE,FALSE,0);
    gtk_box_pack_start(GTK_BOX(box_login_center), login_card, TRUE, TRUE, 0);
    gtk_stack_add_named(GTK_STACK(stack), box_login_center, "login_screen");

    // --- SCREEN 2: GAME ---
    GtkWidget *main_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    box_game_bg = main_hbox;
    gtk_container_set_border_width(GTK_CONTAINER(main_hbox), 20);

    // LEFT: CONTROLS & GAME
    GtkWidget *box_game_left = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_widget_set_hexpand(box_game_left, TRUE);

    // Top Bar (Stats)
    GtkWidget *box_stats = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    add_class(box_stats, "glass-panel");
    lbl_stats_mini = gtk_label_new(""); gtk_label_set_use_markup(GTK_LABEL(lbl_stats_mini), TRUE);
    lbl_level_info = gtk_label_new(""); gtk_label_set_use_markup(GTK_LABEL(lbl_level_info), TRUE);
    GtkWidget *btn_out = gtk_button_new_with_label("EXIT"); 
    g_signal_connect(btn_out, "clicked", G_CALLBACK(on_logout), NULL);
    gtk_box_pack_start(GTK_BOX(box_stats), lbl_stats_mini, TRUE,TRUE,0);
    gtk_box_pack_start(GTK_BOX(box_stats), lbl_level_info, FALSE,FALSE,10);
    gtk_box_pack_start(GTK_BOX(box_stats), btn_out, FALSE,FALSE,0);

    // Controls
    GtkWidget *box_ctrl = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    combo_mode = gtk_combo_box_text_new();
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(combo_mode), NULL, "QUICK MATCH");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(combo_mode), NULL, "TOURNAMENT");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(combo_mode), NULL, "SURVIVAL");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(combo_mode), NULL, "MULTIPLAYER");
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_mode), 0);
    g_signal_connect(combo_mode, "changed", G_CALLBACK(on_mode_changed), NULL);
    combo_series = gtk_combo_box_text_new();
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(combo_series), NULL, "BEST OF 3");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(combo_series), NULL, "BEST OF 5");
    gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(combo_series), NULL, "BEST OF 7");
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo_series), 0);
    g_signal_connect(combo_series, "changed", G_CALLBACK(on_series_changed), NULL);
    gtk_widget_set_no_show_all(combo_series, TRUE);
    check_variant = gtk_check_button_new_with_label("LIZARD-SPOCK");
    g_signal_connect(check_variant, "toggled", G_CALLBACK(on_toggle_variant), NULL);
    gtk_box_pack_start(GTK_BOX(box_ctrl), combo_mode, TRUE,TRUE,0);
    gtk_box_pack_start(GTK_BOX(box_ctrl), combo_series, TRUE,TRUE,0);
    gtk_box_pack_start(GTK_BOX(box_ctrl), check_variant, FALSE,FALSE,0);

    // Info & Result
    lbl_mode_info = gtk_label_new(NULL); update_mode_info();
    lbl_result = gtk_label_new("SYSTEM READY"); 
    gtk_label_set_justify(GTK_LABEL(lbl_result), GTK_JUSTIFY_CENTER);
    gtk_widget_set_size_request(lbl_result, -1, 120);
    lbl_ai_thought = gtk_label_new("AI: Waiting...");
    progress_bar = gtk_progress_bar_new();

    // Buttons Grid
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 15); gtk_grid_set_column_spacing(GTK_GRID(grid), 15);
    gtk_widget_set_halign(grid, GTK_ALIGN_CENTER);
    btn_rock=gtk_button_new_with_label("🪨"); add_class(btn_rock, "move-btn");
    btn_paper=gtk_button_new_with_label("📄"); add_class(btn_paper, "move-btn");
    btn_scissors=gtk_button_new_with_label("✂️"); add_class(btn_scissors, "move-btn");
    btn_lizard=gtk_button_new_with_label("🦎"); add_class(btn_lizard, "move-btn");
    btn_spock=gtk_button_new_with_label("🖖"); add_class(btn_spock, "move-btn");
    g_signal_connect(btn_rock, "clicked", G_CALLBACK(on_move_clicked), GINT_TO_POINTER(1));
    g_signal_connect(btn_paper, "clicked", G_CALLBACK(on_move_clicked), GINT_TO_POINTER(2));
    g_signal_connect(btn_scissors, "clicked", G_CALLBACK(on_move_clicked), GINT_TO_POINTER(3));
    g_signal_connect(btn_lizard, "clicked", G_CALLBACK(on_move_clicked), GINT_TO_POINTER(4));
    g_signal_connect(btn_spock, "clicked", G_CALLBACK(on_move_clicked), GINT_TO_POINTER(5));
    gtk_grid_attach(GTK_GRID(grid), btn_rock, 0,0,1,1);
    gtk_grid_attach(GTK_GRID(grid), btn_paper, 1,0,1,1);
    gtk_grid_attach(GTK_GRID(grid), btn_scissors, 2,0,1,1);
    gtk_grid_attach(GTK_GRID(grid), btn_lizard, 0,1,1,1);
    gtk_grid_attach(GTK_GRID(grid), btn_spock, 2,1,1,1);
    gtk_widget_set_no_show_all(btn_lizard, TRUE); gtk_widget_set_no_show_all(btn_spock, TRUE);

    // Pack Left Side
    gtk_box_pack_start(GTK_BOX(box_game_left), box_stats, FALSE,FALSE,0);
    gtk_box_pack_start(GTK_BOX(box_game_left), box_ctrl, FALSE,FALSE,0);
    gtk_box_pack_start(GTK_BOX(box_game_left), lbl_mode_info, FALSE,FALSE,10);
    gtk_box_pack_start(GTK_BOX(box_game_left), progress_bar, FALSE,FALSE,5);
    gtk_box_pack_start(GTK_BOX(box_game_left), lbl_result, TRUE,TRUE,10);
    gtk_box_pack_start(GTK_BOX(box_game_left), lbl_ai_thought, FALSE,FALSE,5);
    gtk_box_pack_start(GTK_BOX(box_game_left), grid, FALSE,FALSE,20);

    // RIGHT: BATTLE LOG
    GtkWidget *box_game_right = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    add_class(box_game_right, "glass-panel");
    gtk_widget_set_size_request(box_game_right, 200, -1);
    lbl_battle_log = gtk_label_new("<b>📜 LOG</b>\n\nWaiting...");
    gtk_label_set_use_markup(GTK_LABEL(lbl_battle_log), TRUE);
    gtk_label_set_yalign(GTK_LABEL(lbl_battle_log), 0.0); // Align top
    gtk_box_pack_start(GTK_BOX(box_game_right), lbl_battle_log, TRUE,TRUE,0);

    gtk_box_pack_start(GTK_BOX(main_hbox), box_game_left, TRUE,TRUE,0);
    gtk_box_pack_start(GTK_BOX(main_hbox), box_game_right, FALSE,FALSE,0);
    
    gtk_stack_add_named(GTK_STACK(stack), main_hbox, "game_screen");

    gtk_widget_show_all(main_window);
    gtk_main();
    return 0;
}