#include "GameManage.h"
#include "MazeSolver.h"

namespace {
    constexpr int ExitRow = 31;
    constexpr int ExitColumn = 36;
    constexpr Uint32 AutoStepDelay = 70;
}


GameManage::GameManage() {
    //ctor
    initSDL();
    loadImage();
}

bool GameManage::initSDL() {
    if (SDL_Init(SDL_INIT_EVERYTHING)<0) {   //异常情况
        cerr << "Error initializing SDL: " << SDL_GetError() << endl;
        system("pause");
        return false;
    }

    window = SDL_CreateWindow("Example", SDL_WINDOWPOS_UNDEFINED,SDL_WINDOWPOS_UNDEFINED,   //绘制窗口
                              MapSize*MapUnit,MapSize*MapUnit, SDL_WINDOW_SHOWN);

    if (!window) {  //异常情况
        cout << "Error creating window: " << SDL_GetError() << endl;
        system("pause");
        return false;
    }

    winSurface = SDL_GetWindowSurface(window);  //初始化画布

    if (!winSurface) {  //异常情况
        cout << "Error getting surface: " << SDL_GetError() << endl;
        system("pause");
        return false;
    }

    curX = 0;   //初始化小人位置
    curY = 5;
    return true;
}

bool GameManage::loadImage() {
    //分别读取小人、地图、胜利的图片
    SDL_Surface *temp_map = SDL_LoadBMP("map.bmp");
    SDL_Surface *temp_man = SDL_LoadBMP("man.bmp");
    SDL_Surface *temp_win = SDL_LoadBMP("win.bmp");

    // make sure loads succeeded    异常情况处理
    if(!temp_map || !temp_man || !temp_win) {
        cout<<"Error loading images: "<<SDL_GetError()<<endl;
        system("pause");
        return false;
    }

    // format surfaces  读取后释放
    MapLayer = SDL_ConvertSurface(temp_map, winSurface -> format, 0);
    ManLayer = SDL_ConvertSurface(temp_man, winSurface -> format, 0);
    WinLayer = SDL_ConvertSurface(temp_win, winSurface -> format, 0);
    //free temporary surfaces
    SDL_FreeSurface(temp_map);
    SDL_FreeSurface(temp_man);
    SDL_FreeSurface(temp_win);

    // make sure format succeed     异常情况处理
    if(!MapLayer || !ManLayer || !WinLayer) {
        cout<<"Error converting surface: "<<SDL_GetError()<<endl;
        system("pause");
        return false;
    }
    return true;
}

bool GameManage::gameLoop() {
    static bool renderWin = false;
    SDL_Event e;    //用来存放事件
    trail[curX][curY] = true;
    while(SDL_PollEvent(&e)!=0) {   //处理事件
        if (e.type == SDL_QUIT) {   //异常处理
            return false;
        }
        if (!renderWin) {
            //没赢? 处理事件
            switch (e.type) {
                case SDL_KEYDOWN: //按键按下的事件处理
                    switch (e.key.keysym.sym) {
                        //所按下的按键
                        case SDLK_SPACE: {
                            //按下空格的事件处理,开始深度优先算法
                            if (!e.key.repeat) {
                                //第一次按下,非重复(例如长按)
                                const auto canEnter = [this](const int row, const int column) {
                                    //可达lambda函数
                                    return row >= 0 && row < MapSize && column >= 0 && column < MapSize
                                           && mapArray[row][column] == 0; //仅当未越界且非墙壁的情况下可达
                                };

                                const auto onStep = [this](const int row, const int column) {
                                    //回调lambda函数,用于处理自动寻路小人移动后的画布重绘
                                    return animateStep(row, column);
                                };

                                renderWin = maze::findExit(curX, curY, ExitRow, ExitColumn, canEnter, onStep);

                                if (quitRequested) {
                                    //按下退出键?
                                    return false;
                                }
                            }
                            break;
                        }

                //玩家手动寻路事件
                        case SDLK_UP: // KEY_UP:
                            if (canMoveUp(curX, curY)) curX -= 1;
                            break;
                        case SDLK_DOWN: //KEY_DOWN:
                            if (canMoveDown(curX, curY)) curX += 1;
                            break;
                        case SDLK_LEFT: //KEY_LEFT:
                            if (canMoveLeft(curX, curY)) curY -= 1;
                            break;
                        case SDLK_RIGHT: //KEY_RIGHT:
                            if (canMoveRight(curX, curY)) curY += 1;
                            break;
                    }
                    trail[curX][curY] = true;
                    break;
            }
        }
    }

    drawMaze();

    // render win 300*198 pixels    胜利事件
    if(curY == ExitColumn && curX == ExitRow) {
        renderWin = true;
        SDL_Rect dest_win;
        dest_win.x = (740-300)/2;
        dest_win.y = (740-198)/2;
        dest_win.w = 300;
        dest_win.h = 198;
        SDL_BlitScaled(WinLayer, NULL, winSurface, &dest_win);
    }
    SDL_UpdateWindowSurface(window);
    if(renderWin) {
        SDL_Delay(3000);
        return false;   //胜利?sleep后返回false
    }
    return true;    //失败则返回true
}

void GameManage::drawMaze() const {
    SDL_BlitSurface(MapLayer, nullptr, winSurface, nullptr);
    // render man   人像位置确定
    SDL_Rect dest;
    dest.x = curY * MapUnit;
    dest.y = curX * MapUnit;
    dest.w = MapUnit;
    dest.h = MapUnit;
    SDL_BlitScaled(ManLayer, nullptr, winSurface, &dest);

    const Uint32 red = SDL_MapRGB(winSurface -> format, 220, 0, 0);
    for (int row = 0; row < MapSize; ++row) {
        for (int column = 0; column < MapSize; ++column) {
            if (trail[row][column]) {   //走过?绘制红点
                SDL_Rect dot = {column * MapUnit + 2, row * MapUnit + 2, 4, 4};
                SDL_FillRect(winSurface, &dot, red);
            }
        }
    }
}

bool GameManage::animateStep(const int row, const int column) {
    curX = row;
    curY = column;
    trail[row][column] = true;
    drawMaze();
    SDL_UpdateWindowSurface(window);

    const Uint32 start = SDL_GetTicks();    //保存开始时间戳
    Uint32 elapsed = 0; //所经过的时间(ms)
    SDL_Event event;
    while (elapsed < AutoStepDelay) {
        if (SDL_WaitEventTimeout(&event, static_cast<int>(AutoStepDelay - elapsed)) == 1
            && event.type == SDL_QUIT) {    //或得到了事件并且事件为推出时间
            quitRequested = true;
            return false;
        }
        elapsed = SDL_GetTicks() - start;
    }   //本质计时器
    return true;
}

void GameManage::kill() const {
    SDL_FreeSurface(WinLayer);
    SDL_FreeSurface(ManLayer);
    SDL_FreeSurface(MapLayer);

    SDL_DestroyWindow(window);
    SDL_Quit();
}

inline bool GameManage::canMoveRight(const int x, const int y) const {
    if(y+1>MapSize-1) return false;
    if(mapArray[x][y+1]==0) return true;
    else return false;
}

inline bool GameManage::canMoveLeft(const int x, const int y) const {
    if(y-1<0) return false;
    if(mapArray[x][y-1]==0) return true;
    else return false;
}

inline bool GameManage::canMoveUp(const int x, const int y) const {
    if(x-1<0) return false;
    if(mapArray[x-1][y]==0) return true;
    else return false;
}

inline bool GameManage::canMoveDown(const int x, const int y) const {
    if(x+1>MapSize-1) return false;
    if(mapArray[x+1][y]==0) return true;
    else return false;
}
