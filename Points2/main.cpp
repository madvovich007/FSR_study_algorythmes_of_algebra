#include "presenter.hpp"
#include "settings.hpp"
#include "game.hpp"
#include "Errors.hpp"

int main() {
    int code_err = 0;
    Game* game = nullptr;
    try {
        Presenter presenter;
        Settings s = presenter.choose_strategy();
        game = s.create_game(s.get_size(), s.get_size());
        presenter.play(*game);
    }
    catch (const quit_err&) {
        code_err = 0;
    }
    catch (const Errors& err) {
        Presenter::report(err);
        code_err = 1;
    }
    delete game;
    return code_err;
}
