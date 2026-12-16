#pragma once

#include "GuiPaint.h"
#include "GuiTheme.h"
#include "WindowBase.h"
#include "../../core/BoardGame_Framework.h"

#include <algorithm>
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace gui
{
    // Who controls a side: chosen separately for each player.
    enum class PlayerKind
    {
        HUMAN,
        RANDOM,
        AI
    };

    // How one board cell should look on screen.
    struct CellView
    {
        std::string text;
        COLORREF bg = theme::PAPER;
        COLORREF fg = theme::INK;
        bool visible = true; // false: the cell is not part of the board shape
        bool disc = false;   // true: draw a coloured disc instead of text
    };

    /**
     * Generic window for any grid game built on the bgf framework.
     *
     * It owns a bgf::GameEngine, draws the board as a grid of buttons, shows
     * the status, and lets each player be Human / Random / Smart AI with an
     * editable name. A concrete game only overrides a few small hooks.
     */
    template <typename T>
    class GameWindow : public WindowBase
    {
    public:
        using PlayerPtr = std::shared_ptr<bgf::Player<T>>;
        using Players = std::array<PlayerPtr, 2>;
        using Matrix = std::vector<std::vector<T>>;

        explicit GameWindow(HWND menu) : menu_(menu) {}

        ~GameWindow() override
        {
            if (font_cell_)
                DeleteObject(font_cell_);
            if (font_btn_)
                DeleteObject(font_btn_);
        }

        // Builds the window and starts the first game. Call once after construction.
        bool open()
        {
            const auto s = symbols();

            // Which player types this game offers.
            kinds_ = {PlayerKind::HUMAN, PlayerKind::RANDOM};
            const bool smart = has_smart_ai();
            if (smart)
                kinds_.push_back(PlayerKind::AI);

            choice_[0] = PlayerKind::HUMAN;
            choice_[1] = smart ? PlayerKind::AI : PlayerKind::RANDOM;
            for (int i = 0; i < 2; ++i)
                auto_name_[i] = default_name(i, choice_[i]);

            start_new_game(); // creates the board, so we know its size

            rows_ = engine_->get_board().get_rows();
            cols_ = engine_->get_board().get_columns();
            cell_size_ = std::min(100, 480 / std::max(rows_, cols_));

            palette_labels_ = palette();
            const int pal_count = static_cast<int>(palette_labels_.size());
            const int pal_per_row = std::max(1, std::min(PALETTE_PER_ROW, pal_count));
            const int pal_rows = pal_count == 0 ? 0 : (pal_count + pal_per_row - 1) / pal_per_row;

            const int board_w = cols_ * cell_size_ + (cols_ - 1) * GAP;
            const int board_h = rows_ * cell_size_ + (rows_ - 1) * GAP;
            const int client_w = std::max(board_w + 2 * MARGIN, MIN_WIDTH);
            const int palette_h = pal_rows == 0 ? 0 : 14 + pal_rows * (PALETTE_H + GAP);
            const int client_h = TOP + board_h + palette_h + MARGIN;

            if (!create_window(title(), client_w, client_h))
                return false;

            font_btn_ = theme::make_font(16, true);

            // ---- top area: one row per player (name + type) ----
            const int label_x = MARGIN;
            const int edit_x = MARGIN + 78;
            const int combo_x = edit_x + NAME_W + 8;

            for (int i = 0; i < 2; ++i)
            {
                const int y = ROW_Y[i];

                const std::string label = "Player " + to_text(s[i]) + ":";
                add_control("STATIC", label.c_str(), SS_LEFT | SS_CENTERIMAGE,
                            label_x, y, 74, ROW_H, ID_LABEL0 + i);

                name_edit_[i] = add_control("EDIT", auto_name_[i].c_str(),
                                            WS_BORDER | ES_AUTOHSCROLL,
                                            edit_x, y, NAME_W, ROW_H, ID_NAME0 + i);
                SendMessageA(name_edit_[i], EM_SETLIMITTEXT, 16, 0);

                type_box_[i] = add_control("COMBOBOX", "", CBS_DROPDOWNLIST | WS_VSCROLL,
                                           combo_x, y, TYPE_W, 160, ID_TYPE0 + i);
                for (PlayerKind kind : kinds_)
                    SendMessageA(type_box_[i], CB_ADDSTRING, 0,
                                 reinterpret_cast<LPARAM>(kind_text(kind)));
                for (std::size_t k = 0; k < kinds_.size(); ++k)
                    if (kinds_[k] == choice_[i])
                        SendMessageA(type_box_[i], CB_SETCURSEL, k, 0);
            }

            const int btn_x = client_w - MARGIN - BTN_W;
            add_control("BUTTON", "New Game", BS_OWNERDRAW, btn_x, ROW_Y[0], BTN_W, ROW_H, ID_NEW);
            add_control("BUTTON", "Menu", BS_OWNERDRAW, btn_x, ROW_Y[1], BTN_W, ROW_H, ID_MENU);

            // ---- status + hint ----
            status_ = add_control("STATIC", "", SS_CENTER, MARGIN, 100, client_w - 2 * MARGIN, 28, ID_STATUS);
            SendMessageA(status_, WM_SETFONT, reinterpret_cast<WPARAM>(font_bold_), TRUE);
            hint_ = add_control("STATIC", hint().c_str(), SS_CENTER, MARGIN, 130, client_w - 2 * MARGIN, 40, ID_HINT);

            // ---- board ----
            font_cell_ = theme::make_font(cell_size_ * 55 / 100, true);
            const int board_x = (client_w - board_w) / 2;
            for (int r = 0; r < rows_; ++r)
                for (int c = 0; c < cols_; ++c)
                    cells_.push_back(add_control("BUTTON", "", BS_OWNERDRAW,
                                                 board_x + c * (cell_size_ + GAP),
                                                 TOP + r * (cell_size_ + GAP),
                                                 cell_size_, cell_size_, ID_CELL0 + r * cols_ + c));

            // ---- palette (numbers / letters), centred row by row ----
            for (int i = 0; i < pal_count; ++i)
            {
                const int row = i / pal_per_row;
                const int col = i % pal_per_row;
                const int in_row = std::min(pal_per_row, pal_count - row * pal_per_row);
                const int row_w = in_row * PALETTE_W + (in_row - 1) * GAP;
                const int x = (client_w - row_w) / 2 + col * (PALETTE_W + GAP);
                const int y = TOP + board_h + 14 + row * (PALETTE_H + GAP);
                palette_buttons_.push_back(add_control("BUTTON", palette_labels_[i].c_str(), BS_OWNERDRAW,
                                                       x, y, PALETTE_W, PALETTE_H, ID_PALETTE0 + i));
            }

            refresh();
            schedule_ai_if_needed();
            return true;
        }

    protected:
        // =============== hooks a concrete game overrides ===============

        virtual std::string title() const = 0;
        virtual std::shared_ptr<bgf::Board<T>> make_board() const = 0;

        // One line of rules shown under the status.
        virtual std::string hint() const { return {}; }

        // Symbols of player 1 and player 2.
        virtual std::array<T, 2> symbols() const
        {
            if constexpr (std::is_same_v<T, char>)
                return {'X', 'O'};
            else
                return {static_cast<T>(1), static_cast<T>(2)};
        }

        // Return a Minimax/AI player, or nullptr if the game has none.
        virtual PlayerPtr make_smart_ai(const std::string & /*name*/, T /*self*/, T /*opponent*/) const
        {
            return nullptr;
        }

        // How a board value looks on screen.
        virtual CellView cell_view(int /*row*/, int /*col*/, const T &value) const
        {
            CellView view;
            view.text = to_text(value);
            view.fg = symbol_color(value);
            return view;
        }

        // Turns a click on (row, col) into a move. Return nullopt for "no move yet".
        virtual std::optional<bgf::Move<T>> make_move(int row, int col)
        {
            return bgf::Move<T>(row, col, current_symbol());
        }

        // Optional row of choice buttons (numbers, letters) shown under the board.
        virtual std::vector<std::string> palette() const { return {}; }
        virtual bool palette_enabled(int /*index*/, const Matrix & /*matrix*/) const { return true; }

        virtual std::string player_label(const bgf::Player<T> &player) const
        {
            return player.get_name() + " (" + to_text(player.get_symbol()) + ")";
        }

        virtual void on_new_game() {}
        virtual void on_move_applied() {}

        // =============== helpers for subclasses ===============

        const bgf::Board<T> &board() const { return engine_->get_board(); }
        T current_symbol() const { return engine_->get_current_player().get_symbol(); }
        int selected_palette() const { return palette_selected_; }

        void set_message(const std::string &text, COLORREF color = theme::DANGER)
        {
            message_ = text;
            message_color_ = color;
        }

        static std::string to_text(const T &value)
        {
            if constexpr (std::is_same_v<T, char>)
                return value == ' ' ? std::string() : std::string(1, value);
            else
                return value == T{} ? std::string() : std::to_string(value);
        }

        static COLORREF symbol_color(const T &value)
        {
            if constexpr (std::is_same_v<T, char>)
            {
                switch (value)
                {
                case 'X':
                    return theme::X_COLOR;
                case 'O':
                    return theme::O_COLOR;
                case 'S':
                    return theme::S_COLOR;
                case 'U':
                    return theme::U_COLOR;
                default:
                    return theme::INK;
                }
            }
            else
            {
                return (value % 2 != 0) ? theme::X_COLOR : theme::O_COLOR;
            }
        }

        // =============== window plumbing ===============

        LRESULT on_message(UINT msg, WPARAM wp, LPARAM lp) override
        {
            switch (msg)
            {
            case WM_COMMAND:
                handle_command(LOWORD(wp), HIWORD(wp));
                return 0;

            case WM_DRAWITEM:
                handle_draw(*reinterpret_cast<const DRAWITEMSTRUCT *>(lp));
                return TRUE;

            case WM_TIMER:
                if (wp == ID_TIMER_AI)
                {
                    run_ai_turn();
                    return 0;
                }
                break;

            case WM_DESTROY:
                KillTimer(hwnd_, ID_TIMER_AI);
                if (menu_ && IsWindow(menu_))
                    PostMessageA(menu_, WM_GAME_CLOSED, 0, 0);
                return 0;
            }
            return WindowBase::on_message(msg, wp, lp);
        }

        COLORREF static_color(HWND control) const override
        {
            if (control == status_)
                return status_color_;
            if (control == hint_)
                return theme::MUTED;
            return theme::INK;
        }

    private:
        enum : int
        {
            ID_NEW = 11,
            ID_MENU = 12,
            ID_STATUS = 13,
            ID_HINT = 14,
            ID_TYPE0 = 20, // 20, 21
            ID_NAME0 = 30, // 30, 31
            ID_LABEL0 = 40, // 40, 41
            ID_CELL0 = 1000,
            ID_PALETTE0 = 2000
        };
        static constexpr UINT_PTR ID_TIMER_AI = 1;

        static constexpr int MARGIN = 20;
        static constexpr int GAP = 5;
        static constexpr int TOP = 182;
        static constexpr int MIN_WIDTH = 580;
        static constexpr int ROW_H = 28;
        static constexpr int NAME_W = 150;
        static constexpr int TYPE_W = 125;
        static constexpr int BTN_W = 120;
        static constexpr int PALETTE_W = 44;
        static constexpr int PALETTE_H = 36;
        static constexpr int PALETTE_PER_ROW = 9;
        static constexpr int ROW_Y[2] = {16, 54};

        static const char *kind_text(PlayerKind kind)
        {
            switch (kind)
            {
            case PlayerKind::HUMAN:
                return "Human";
            case PlayerKind::RANDOM:
                return "Random";
            case PlayerKind::AI:
            default:
                return "Smart AI";
            }
        }

        bool has_smart_ai() const
        {
            const auto s = symbols();
            return make_smart_ai("AI", s[1], s[0]) != nullptr;
        }

        std::string default_name(int index, PlayerKind kind) const
        {
            switch (kind)
            {
            case PlayerKind::RANDOM:
                return "Random bot";
            case PlayerKind::AI:
                return "Smart AI";
            case PlayerKind::HUMAN:
            default:
                return "Player " + to_text(symbols()[index]);
            }
        }

        // Name typed in the edit box (or a default when it is empty).
        std::string read_name(int index) const
        {
            std::string text;
            if (name_edit_[index])
            {
                char buffer[64] = {0};
                GetWindowTextA(name_edit_[index], buffer, sizeof(buffer));
                text = buffer;
            }
            const std::size_t first = text.find_first_not_of(" \t");
            const std::size_t last = text.find_last_not_of(" \t");
            text = (first == std::string::npos) ? std::string() : text.substr(first, last - first + 1);

            return text.empty() ? default_name(index, choice_[index]) : text;
        }

        PlayerPtr make_player(int index) const
        {
            const auto s = symbols();
            const std::string name = read_name(index);
            const T self = s[index];
            const T other = s[1 - index];

            PlayerPtr player;
            switch (choice_[index])
            {
            case PlayerKind::AI:
                player = make_smart_ai(name, self, other);
                if (!player)
                    player = std::make_shared<bgf::RandomPlayer<T>>(name, self);
                break;
            case PlayerKind::RANDOM:
                player = std::make_shared<bgf::RandomPlayer<T>>(name, self);
                break;
            case PlayerKind::HUMAN:
            default:
                player = std::make_shared<bgf::Player<T>>(name, self, bgf::PlayerType::HUMAN);
                break;
            }
            return player;
        }

        Players make_players() const
        {
            return {make_player(0), make_player(1)};
        }

        // ---------------- game flow ----------------

        void start_new_game()
        {
            if (hwnd_)
                KillTimer(hwnd_, ID_TIMER_AI);

            std::shared_ptr<bgf::Board<T>> new_board = make_board();
            engine_ = std::make_unique<bgf::GameEngine<T>>(new_board, make_players(), nullptr);

            palette_selected_ = -1;
            message_.clear();
            on_new_game();

            if (hwnd_ && !cells_.empty())
            {
                refresh();
                schedule_ai_if_needed();
            }
        }

        void on_type_changed(int index)
        {
            const LRESULT sel = SendMessageA(type_box_[index], CB_GETCURSEL, 0, 0);
            if (sel < 0 || static_cast<std::size_t>(sel) >= kinds_.size())
                return;

            choice_[index] = kinds_[static_cast<std::size_t>(sel)];

            // Replace the name only if the user did not type their own.
            char buffer[64] = {0};
            GetWindowTextA(name_edit_[index], buffer, sizeof(buffer));
            const std::string current = buffer;
            if (current.empty() || current == auto_name_[index])
            {
                auto_name_[index] = default_name(index, choice_[index]);
                SetWindowTextA(name_edit_[index], auto_name_[index].c_str());
            }

            start_new_game();
        }

        bool game_in_progress() const
        {
            return engine_->get_status() == bgf::GameStatus::IN_PROGRESS;
        }

        bool human_to_move() const
        {
            return game_in_progress() &&
                   engine_->get_current_player().get_type() == bgf::PlayerType::HUMAN;
        }

        void on_cell_clicked(int index)
        {
            if (!human_to_move())
                return;

            message_.clear();
            std::optional<bgf::Move<T>> move = make_move(index / cols_, index % cols_);

            if (!move)
            {
                refresh();
                return;
            }
            if (!engine_->submit_move(*move))
            {
                set_message("Invalid move, try again.");
                refresh();
                return;
            }

            palette_selected_ = -1;
            on_move_applied();
            refresh();
            schedule_ai_if_needed();
        }

        void schedule_ai_if_needed()
        {
            if (!game_in_progress() || human_to_move())
                return;

            set_message(engine_->get_current_player().get_name() + " is thinking...", theme::ACCENT);
            refresh();
            RedrawWindow(hwnd_, nullptr, nullptr, RDW_UPDATENOW | RDW_ALLCHILDREN);
            SetTimer(hwnd_, ID_TIMER_AI, 350, nullptr);
        }

        void run_ai_turn()
        {
            KillTimer(hwnd_, ID_TIMER_AI);
            message_.clear();

            const bool moved = engine_->step_ai();
            if (!moved && game_in_progress())
                set_message("The computer has no move.");

            refresh();
            if (moved)
                schedule_ai_if_needed();
        }

        // ---------------- screen update ----------------

        void refresh()
        {
            if (!engine_ || cells_.empty())
                return;

            const Matrix matrix = engine_->get_board().get_display_matrix();

            views_.assign(cells_.size(), CellView{});
            for (int r = 0; r < rows_; ++r)
            {
                for (int c = 0; c < cols_; ++c)
                {
                    const std::size_t i = static_cast<std::size_t>(r * cols_ + c);
                    views_[i] = cell_view(r, c, matrix[r][c]);
                    ShowWindow(cells_[i], views_[i].visible ? SW_SHOW : SW_HIDE);
                    InvalidateRect(cells_[i], nullptr, FALSE);
                }
            }

            const bool can_play = human_to_move();
            palette_ok_.assign(palette_buttons_.size(), false);
            for (std::size_t i = 0; i < palette_buttons_.size(); ++i)
            {
                palette_ok_[i] = can_play && palette_enabled(static_cast<int>(i), matrix);
                InvalidateRect(palette_buttons_[i], nullptr, FALSE);
            }
            if (palette_selected_ >= 0 && !palette_ok_[palette_selected_])
                palette_selected_ = -1;

            update_status();
        }

        void update_status()
        {
            std::string text;
            COLORREF color = theme::INK;
            const bgf::GameStatus status = engine_->get_status();

            if (status != bgf::GameStatus::IN_PROGRESS)
            {
                text = engine_->get_status_message();
                color = (status == bgf::GameStatus::DRAW) ? theme::MUTED : theme::GOOD;
            }
            else if (!message_.empty())
            {
                text = message_;
                color = message_color_;
            }
            else
            {
                text = "Turn: " + player_label(engine_->get_current_player());
            }

            status_color_ = color;
            SetWindowTextA(status_, text.c_str());
            InvalidateRect(status_, nullptr, TRUE);
        }

        // ---------------- Win32 events ----------------

        void handle_command(int id, int code)
        {
            if (id >= ID_TYPE0 && id < ID_TYPE0 + 2)
            {
                if (code == CBN_SELCHANGE)
                    on_type_changed(id - ID_TYPE0);
                return;
            }

            if (code != BN_CLICKED)
                return;

            if (id == ID_NEW)
                start_new_game(); // also applies the names typed in the boxes
            else if (id == ID_MENU)
                DestroyWindow(hwnd_);
            else if (id >= ID_CELL0 && id < ID_CELL0 + static_cast<int>(cells_.size()))
                on_cell_clicked(id - ID_CELL0);
            else if (id >= ID_PALETTE0 && id < ID_PALETTE0 + static_cast<int>(palette_buttons_.size()))
            {
                const int index = id - ID_PALETTE0;
                if (palette_ok_[index])
                {
                    palette_selected_ = index;
                    message_.clear();
                    refresh();
                }
            }
        }

        void handle_draw(const DRAWITEMSTRUCT &dis)
        {
            const int id = static_cast<int>(dis.CtlID);

            if (id == ID_NEW)
                draw_button(dis, theme::ACCENT, theme::WHITE, font_btn_);
            else if (id == ID_MENU)
                draw_button(dis, RGB(96, 106, 128), theme::WHITE, font_btn_);
            else if (id >= ID_CELL0 && id < ID_CELL0 + static_cast<int>(cells_.size()))
                draw_cell(dis, static_cast<std::size_t>(id - ID_CELL0));
            else if (id >= ID_PALETTE0 && id < ID_PALETTE0 + static_cast<int>(palette_buttons_.size()))
                draw_palette_button(dis, id - ID_PALETTE0);
        }

        void draw_cell(const DRAWITEMSTRUCT &dis, std::size_t index)
        {
            fill_background(dis.hDC, dis.rcItem, theme::BG);
            if (index >= views_.size())
                return;

            const CellView &view = views_[index];
            const bool pressed = (dis.itemState & ODS_SELECTED) != 0 && human_to_move();
            const COLORREF body = pressed ? shade(view.bg, -14) : view.bg;

            draw_tile(dis.hDC, dis.rcItem, body, view.disc ? shade(view.bg, -20) : theme::EDGE, 16);

            if (view.disc)
                draw_disc(dis.hDC, dis.rcItem, view.fg);
            else if (!view.text.empty())
                draw_label(dis.hDC, dis.rcItem, view.text, font_cell_, view.fg);
        }

        void draw_palette_button(const DRAWITEMSTRUCT &dis, int index)
        {
            const bool enabled = palette_ok_[index];
            const bool selected = index == palette_selected_;

            fill_background(dis.hDC, dis.rcItem, theme::BG);
            draw_tile(dis.hDC, dis.rcItem,
                      selected ? theme::ACCENT : theme::PAPER,
                      enabled ? theme::EDGE : RGB(226, 230, 238), 10);
            draw_label(dis.hDC, dis.rcItem, palette_labels_[index], font_bold_,
                       selected ? theme::WHITE : (enabled ? theme::INK : RGB(188, 195, 208)));
        }

        // ---------------- data ----------------

        HWND menu_;
        std::unique_ptr<bgf::GameEngine<T>> engine_;

        std::vector<PlayerKind> kinds_;                      // types offered by this game
        std::array<PlayerKind, 2> choice_ = {PlayerKind::HUMAN, PlayerKind::RANDOM};
        std::array<std::string, 2> auto_name_;               // last automatically chosen name
        std::array<HWND, 2> name_edit_ = {nullptr, nullptr};
        std::array<HWND, 2> type_box_ = {nullptr, nullptr};

        int rows_ = 0;
        int cols_ = 0;
        int cell_size_ = 0;

        HFONT font_cell_ = nullptr;
        HFONT font_btn_ = nullptr;
        HWND status_ = nullptr;
        HWND hint_ = nullptr;
        std::vector<HWND> cells_;
        std::vector<HWND> palette_buttons_;

        std::vector<CellView> views_;
        std::vector<std::string> palette_labels_;
        std::vector<bool> palette_ok_;
        int palette_selected_ = -1;

        std::string message_;
        COLORREF message_color_ = theme::DANGER;
        COLORREF status_color_ = theme::INK;
    };

    // Creates and opens a game window of type G (used by the menu's game list).
    template <typename G>
    std::unique_ptr<WindowBase> launch(HWND menu)
    {
        auto window = std::make_unique<G>(menu);
        if (!window->open())
            return nullptr;
        return window;
    }
} // namespace gui
