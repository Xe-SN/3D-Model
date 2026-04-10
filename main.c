#include <stddef.h>
#include <raylib.h>
#include "./lib/tinyfiledialogs.h"

int main(){
//Tiny File Manager setup

    char const *File_Filter[3] ={"*.obj","*.gltf/glb","*.vox"};
    char const *selection = tinyfd_openFileDialog(
        "Select File", //What to do text
        "/home/sn/",//Default path
        3,//option available
        File_Filter,//file patterns
        NULL,//Filter Description
        0// 0->single file selection & 1-> mulyiple file selection

    );
    if(!selection){
        return 0;
    }

// Raylib Screen Start

    const int screenWidth = 1200;
    const int screenHeight = 750;

    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(screenWidth,screenHeight,"Simple Model Viewer 1.0");

    //Camera Setup
    Camera camera = {0};
    camera.position = (Vector3){10.0f,10.0f,10.0f};
    camera.target = (Vector3){0.0f,0.0f,0.0f};
    camera.up = (Vector3){0.0f,1.0f,0.0f};
    camera.fovy = 55.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    // For Model
    Model model = LoadModel(selection);

    //For Texture [Needs to be done]
    //.........
    SetTargetFPS(60);

    while(!WindowShouldClose()){
        UpdateCamera(&camera, CAMERA_THIRD_PERSON);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Description:\nCursor to Rotate Camera\nw,a,s,d for movement",10,50,14,DARKGRAY);
        BeginMode3D(camera);
        DrawModel(model, (Vector3){0,0,0},1.0f,ORANGE);
        DrawGrid(100,1.0f);
        EndMode3D();
        DrawFPS(10,10);
        EndDrawing();
    }
    UnloadModel(model);
    CloseWindow();
    return 0;

}
