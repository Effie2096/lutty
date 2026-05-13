// Copyright (c) 2026 Faith. All Rights Reserved.
#include "raylib.h"
#include <format>
#include <vector>

typedef struct {
  Vector2 point;
} Node;

const std::vector<Node> nodes = {
    (Node){(Vector2){10, 10}},
    (Node){(Vector2){20, 60}},
    (Node){(Vector2){60, 20}},
    (Node){(Vector2){80, 40}},
};

int main(int argc, char **argv) {
  const int screenWidth = 800;
  const int screenHeight = 450;

  const float axisOffset = 10.0f;

  // SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(screenWidth, screenHeight, "lutty");

  SetTargetFPS(60);

  while (!WindowShouldClose()) // Detect window close button or ESC key
  {

    const int ww = GetScreenWidth();
    const int wh = GetScreenHeight();
    const float graph_width = ww - (ww * 0.3f);
    const float graph_height = wh - (wh * 0.3f);

    BeginDrawing();

    ClearBackground(RAYWHITE);

    const float graph_x = (ww / 2.0f) - (graph_width / 2.0f);
    const float graph_y = (wh / 2.0f) - (graph_height / 2.0f);

    DrawRectangleLinesEx((Rectangle){(ww / 2.0f) - (graph_width / 2.0f),
                                     (wh / 2.0f) - (graph_height / 2.0f),
                                     graph_width, graph_height},
                         1.0f, (Color){0, 0, 0, 255});

    DrawLineEx((Vector2){graph_x - axisOffset, graph_y + graph_height},
               (Vector2){graph_x + graph_width, graph_y + graph_height}, 3.0f,
               (Color){0, 0, 0, 255});

    DrawLineEx((Vector2){graph_x, graph_y + graph_height + axisOffset},
               (Vector2){graph_x, graph_y}, 3.0f, (Color){0, 0, 0, 255});

    float xMax = 0;
    float yMax = 0;
    for (int i = 0; i < nodes.size(); i++) {
      if (nodes[i].point.x > xMax) {
        xMax = nodes[i].point.x;
      }
      if (nodes[i].point.y > yMax) {
        yMax = nodes[i].point.x;
      }
    }

    const std::string xOrigin = std::format("{0}", 0);
    const std::string xRange = std::format("{0}", xMax);
    const std::string yOrigin = std::format("{0}", 0);
    const std::string yRange = std::format("{0}", yMax);

    const int fontSize = 16;

    DrawText(xOrigin.c_str(),
             graph_x - (MeasureText(xOrigin.c_str(), fontSize) / 2.0f),
             graph_y + graph_height + axisOffset, fontSize,
             (Color){0, 0, 0, 255});
    DrawText(
        std::format("{0}", xMax).c_str(),
        graph_x + graph_width - (MeasureText(xRange.c_str(), fontSize) / 2.0f),
        graph_y + graph_height + axisOffset, fontSize, (Color){0, 0, 0, 255});

    DrawText(std::format("{0}", 0).c_str(),
             graph_x - axisOffset - (MeasureText(yOrigin.c_str(), fontSize)),
             graph_y + graph_height - (axisOffset / 2.0f), fontSize,
             (Color){0, 0, 0, 255});
    DrawText(std::format("{0}", yMax).c_str(),
             graph_x - axisOffset - (MeasureText(yRange.c_str(), fontSize)),
             graph_y - (axisOffset / 2.0f), fontSize, (Color){0, 0, 0, 255});

    // TODO: Normalize node coordinates to graph range and draw nodes <07-05-26>

    EndDrawing();
  }

  CloseWindow();

  return 0;
}
