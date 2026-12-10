#include "GameManage.h"


int main( int argc, char * argv[] ) {
    GameManage *gm;
    gm = new GameManage();
    while(gm->gameLoop()) {
        SDL_Delay(10);
    }
    gm->kill();

    return 0;
}
