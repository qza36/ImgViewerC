#include <SDL2/SDL.h>
#include <SDL2/SDL_surface.h>

#include <iostream>

int main() {
  FILE* in = stdin;
  // FILE *in;
  // in  = fopen("/Users/zhiangqi/CLionProjects/ImgViewerC/img.ppm","r");
  const auto ps = static_cast<char*>(calloc(1000, sizeof(char)));
  // READ FIRST LINE
  fgets(ps, 1000, in);
  // READ SECOND LINE
  fgets(ps, 1000, in);
  free(ps);
  // READ THIRD LINE
  const auto dimensions = static_cast<char*>(calloc(1000, sizeof(char)));
  fgets(dimensions, 1000, in);

  int width = {};
  int height = {};
  sscanf(dimensions, "%d %d\n", &width, &height);
  printf(dimensions, "%d %d\n", width, height);
  // 初始化 SDL 视频子系统
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    std::cerr << "SDL 初始化失败: " << SDL_GetError() << std::endl;
    return 1;
  }
  SDL_Window* ImgWindow = SDL_CreateWindow("ImgViewer", SDL_WINDOWPOS_CENTERED,
                                           SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN);
  if (!ImgWindow) {
    std::cerr << "窗口创建失败: " << SDL_GetError() << std::endl;
    SDL_Quit();
    return 1;
  }

  // macOS 需要事件循环才能正常显示窗口
  bool running = true;
  SDL_Event event;
  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      }
    }
    SDL_Surface* ImgSurface = SDL_GetWindowSurface(ImgWindow);

    Uint8 r, g, b;
    r = 0xFF;
    g = b = 0x00;
    Uint32 color = SDL_MapRGB(ImgSurface->format, r, g, b);
    SDL_Rect pixel = (SDL_Rect){0, 0, 1, 1};
    for (int x = 0; x < width; x++) {
      for (int y = 0; y < height; y++) {
        pixel.x = x;
        pixel.y = y;
        SDL_FillRect(ImgSurface, &pixel, color);
      }
    }
    SDL_UpdateWindowSurface(ImgWindow);
    SDL_Delay(16);
  }
  SDL_DestroyWindow(ImgWindow);
  SDL_Quit();
  return 0;
}