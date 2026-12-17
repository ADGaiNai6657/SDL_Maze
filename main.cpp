#include "GameManage.h"

int main() {
    auto* gm = new GameManage();
    
    while(gm -> gameLoop()) {
        SDL_Delay(10);
    }

    gm->kill();
}
