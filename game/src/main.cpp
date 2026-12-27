#include "app.h"
#include <engine/exception.h>

int main(int argc, char* argv[]) {
    Game::App *app = nullptr;
    try {
        app = new Game::App();
        app->run();
    } catch(Engine::Exception e) {
        if (app != nullptr) {
            app->getWindow().showErrorMessageBox("Error", e.what());
        } else {
            throw e;
        }
    }

    return 0;
}