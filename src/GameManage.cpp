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
    if(SDL_Init(SDL_INIT_EVERYTHING)<0) {
        cout<<"Error initializing SDL: "<<SDL_GetError()<<endl;
        system("pause");
        return false;
    }

    window = SDL_CreateWindow("Example", SDL_WINDOWPOS_UNDEFINED,SDL_WINDOWPOS_UNDEFINED,
                              MapSize*MapUnit,MapSize*MapUnit, SDL_WINDOW_SHOWN);
    if(!window) {
        cout<<"Error creating window: "<<SDL_GetError()<<endl;
        system("pause");
        return false;
    }
    winSurface = SDL_GetWindowSurface(window);
    if(!winSurface) {
        cout<<"Error getting surface: "<<SDL_GetError()<<endl;
        system("pause");
        return false;
    }
    curX = 0;
    curY = 5;
    return true;
}

bool GameManage::loadImage() {
    SDL_Surface *temp_map = SDL_LoadBMP("map.bmp");
    SDL_Surface *temp_man = SDL_LoadBMP("man.bmp");
    SDL_Surface *temp_win = SDL_LoadBMP("win.bmp");

    // make sure loads succeeded
    if(!temp_map || !temp_man || !temp_win) {
        cout<<"Error loading images: "<<SDL_GetError()<<endl;
        system("pause");
        return false;
    }

    // format surfaces
    MapLayer = SDL_ConvertSurface(temp_map,winSurface->format,0);
    ManLayer = SDL_ConvertSurface(temp_man,winSurface->format,0);
    WinLayer = SDL_ConvertSurface(temp_win, winSurface->format, 0);
    //free temporary surfaces
    SDL_FreeSurface(temp_map);
    SDL_FreeSurface(temp_man);
    SDL_FreeSurface(temp_win);

    // make sure format successed
    if(!MapLayer || !ManLayer || !WinLayer) {
        cout<<"Error converting surface: "<<SDL_GetError()<<endl;
        system("pause");
        return false;
    }
    return true;
}

bool GameManage::gameLoop() {
    static bool renderWin = false;
    SDL_Event e;
    trail[curX][curY] = true;
    while(SDL_PollEvent(&e)!=0) {
        if (e.type == SDL_QUIT) {
            return false;
        }
        if(!renderWin) {
            switch(e.type) {
                case SDL_KEYDOWN:
                switch(e.key.keysym.sym) {
                case SDLK_SPACE: {
                    if (!e.key.repeat) {
                        const auto canEnter = [this](int row, int column) {
                            return row >= 0 && row < MapSize && column >= 0 && column < MapSize
                                && mapArray[row][column] == 0;
                        };
                        const auto onStep = [this](int row, int column) {
                            return animateStep(row, column);
                        };
                        renderWin = maze::findExit(curX, curY, ExitRow, ExitColumn, canEnter, onStep);
                        if (quitRequested) {
                            return false;
                        }
                    }
                    break;
                }
                case SDLK_UP:// KEY_UP:
                    if(canMoveUp(curX,curY)) curX-=1;
                    break;
                case SDLK_DOWN://KEY_DOWN:
                    if(canMoveDown(curX,curY)) curX+=1;
                    break;
                case SDLK_LEFT://KEY_LEFT:
                    if(canMoveLeft(curX,curY)) curY-=1;
                    break;
                case SDLK_RIGHT://KEY_RIGHT:
                    if(canMoveRight(curX,curY)) curY+=1;
                    break;
                }
                trail[curX][curY] = true;
                break;
            }
        }
    }

    drawMaze();

    // render win 300*198 pixels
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
        return false;
    }
    return true;
}

void GameManage::drawMaze() {
    SDL_BlitSurface(MapLayer, nullptr, winSurface, nullptr);
    // render man
    SDL_Rect dest;
    dest.x = curY * MapUnit;
    dest.y = curX * MapUnit;
    dest.w = MapUnit;
    dest.h = MapUnit;
    SDL_BlitScaled(ManLayer, NULL, winSurface, &dest);

    const Uint32 red = SDL_MapRGB(winSurface->format, 220, 0, 0);
    for (int row = 0; row < MapSize; ++row) {
        for (int column = 0; column < MapSize; ++column) {
            if (trail[row][column]) {
                SDL_Rect dot = {column * MapUnit + 2, row * MapUnit + 2, 4, 4};
                SDL_FillRect(winSurface, &dot, red);
            }
        }
    }
}

bool GameManage::animateStep(int row, int column) {
    curX = row;
    curY = column;
    trail[row][column] = true;
    drawMaze();
    SDL_UpdateWindowSurface(window);

    const Uint32 start = SDL_GetTicks();
    Uint32 elapsed = 0;
    SDL_Event event;
    while (elapsed < AutoStepDelay) {
        if (SDL_WaitEventTimeout(&event, static_cast<int>(AutoStepDelay - elapsed)) == 1
            && event.type == SDL_QUIT) {
            quitRequested = true;
            return false;
        }
        elapsed = SDL_GetTicks() - start;
    }
    return true;
}

void GameManage::kill() {
    SDL_FreeSurface(WinLayer);
    SDL_FreeSurface(ManLayer);
    SDL_FreeSurface(MapLayer);

    SDL_DestroyWindow(window);
    SDL_Quit();
}

bool GameManage::canMoveRight(int x,int y) {
    if(y+1>MapSize-1) return false;
    if(mapArray[x][y+1]==0) return true;
    else return false;
}

bool GameManage::canMoveLeft(int x,int y) {
    if(y-1<0) return false;
    if(mapArray[x][y-1]==0) return true;
    else return false;
}

bool GameManage::canMoveUp(int x,int y) {
    if(x-1<0) return false;
    if(mapArray[x-1][y]==0) return true;
    else return false;
}

bool GameManage::canMoveDown(int x,int y) {
    if(x+1>MapSize-1) return false;
    if(mapArray[x+1][y]==0) return true;
    else return false;
}
