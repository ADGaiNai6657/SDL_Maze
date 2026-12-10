#include "GameManage.h"


GameManage::GameManage() {
    //ctor
    initSDL();
    loadImage();
}

GameManage::~GameManage() {
    //dtor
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
    SDL_Surface *temp_map,*temp_man, *temp_win;
    temp_map = SDL_LoadBMP("map.bmp");
    temp_man = SDL_LoadBMP("man.bmp");
    temp_win = SDL_LoadBMP("win.bmp");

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
    // render map
    SDL_BlitSurface(MapLayer,NULL,winSurface,NULL);
    while(SDL_PollEvent(&e)!=0) {
        if(!renderWin) {
            switch(e.type) {
                case SDL_KEYDOWN:
                switch(e.key.keysym.sym) {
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
                break;
            }
        }
    }

    // render man
    SDL_Rect dest;
    dest.x = curY * MapUnit;
    dest.y = curX * MapUnit;
    dest.w = MapUnit;
    dest.h = MapUnit;
    SDL_BlitScaled(ManLayer, NULL, winSurface, &dest);

    // render win 300*198 pixels
    if(curY == 36 && curX == 31) {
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
