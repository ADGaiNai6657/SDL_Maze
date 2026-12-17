#include "GameManage.h"

int main() {
    auto* gm = new GameManage();

    while(gm -> gameLoop()) {   //胜利的时候gameloop返回false,即推出尝试
        SDL_Delay(10);  //否则,中间sleep 10ms 后进行下一轮调用
    }

    gm->kill();
}
