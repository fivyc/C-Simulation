#include "raylib.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define WIDTH 320
#define HEIGHT 180 

enum materials {
   EMPTY,
   SAND,
   WATER
};

Color waterColors[3] = {
    { 85, 191, 232, 255 },   
    { 41, 152, 209, 255 },  
    { 22, 119, 184, 255 }   
};

const char *materialNames[3] = {
    "EMPTY",
    "SAND",
    "WATER"
};

float circleRadius(int state){
    if (state == 0){
        return 8.0f;
    }else if (state == 1){
        return 16.0f;
    }else if (state == 2){
        return 24.0f;
    }
    return 8.0f;
}

void Size_change(float x, int *state){
   if (x == 1.0f && *state<2){
    *state +=1;
   }else if (x == -1.0f && *state>0){
    *state -=1;
   }
}



int count_water(int world[WIDTH][HEIGHT]){
    int count = 0;
    for (int i = 0; i<WIDTH; i++){
        for (int j = 0; j<HEIGHT; j++){
            if (world[i][j] == WATER){
                count++;
            }
        }
    }
    return count;
}


void material_selection(int *selectedMaterial, int world[WIDTH][HEIGHT]){
   if (IsKeyPressed(KEY_ONE)){
    *selectedMaterial = SAND;
   }else if(IsKeyPressed(KEY_TWO)){
    *selectedMaterial = WATER;
   }else if (IsKeyPressed(KEY_R)){
      for (int i = 0; i<WIDTH; i++){
        for (int j = 0; j<=HEIGHT; j++){
            world[i][j] = EMPTY;
        }
      }
   }
}


void drawPixels(int world[WIDTH][HEIGHT], Color sandColors[WIDTH][HEIGHT]){
    for (int i = 0; i<WIDTH; i++){
        for (int j = 0; j<HEIGHT; j++){
            if (world[i][j] == SAND){
                DrawRectangle(i*4, j*4, 4, 4, sandColors[i][j]);
            }else if(world[i][j] == WATER){
                DrawRectangle(i*4, j*4, 4, 4, waterColors[1]);
            }
        }
    }
}





void set_elements(int world [WIDTH][HEIGHT], int paintSize, int selectedMaterial, int x, int y){
 for (int i = (x + (-paintSize - 2)); i<=x + (paintSize + 2); i++){ 
    for (int j = (y + (-paintSize - 2)); j<= y + (paintSize + 2); j++){
        int temp = rand();
        if (temp%2 == 0){
        world[i][j] = selectedMaterial;
        }
         
    }
 }
            
}


void sand_physics(int world[WIDTH][HEIGHT]){
    for (int i = 0; i<WIDTH; i++){
    for (int j = HEIGHT - 2; j>0; j--){           //handling falling from bottom up 
        if (world[i][j] == SAND ){
         
           if ( world[i][j+1] == EMPTY || world[i][j+1] == WATER){
            if (world[i][j+1] == WATER){
                world[i][j] = WATER;
                world[i][j+1] = SAND;
            }else{
            world[i][j] = EMPTY;
            world[i][j+1] = SAND;
            }
           }else{
            int num = rand();
            if (num%2 == 0){
                if (world[i-1][j+1] == EMPTY || world[i-1][j+1] == WATER){
                    if (world[i-1][j+1] == WATER){
                    world[i][j] = WATER;
                    world[i-1][j+1] = SAND;
                    }else{
                      world[i-1][j+1] = SAND;
                      world[i][j] = EMPTY;
                    }
                }else if (world[i+1][j+1] == EMPTY || world[i+1][j+1] == WATER){
                    if (world[i+1][j+1] == WATER){
                        world[i+1][j+1] = SAND;
                        world[i][j] = WATER;
                    }else{
                    world[i+1][j+1] = SAND;
                    world[i][j] = EMPTY;
                    }
                }
            }else{
                if (world[i+1][j+1] == EMPTY || world[i+1][j+1] == WATER){
                    if (world[i+1][j+1] == WATER){
                        world[i+1][j+1] = SAND;
                        world[i][j] = WATER;
                    }else{
                    world[i+1][j+1] = SAND;
                    world[i][j] = EMPTY;  
                    }
                }else if (world[i-1][j+1] == EMPTY || world[i-1][j+1] == WATER){
                    if (world[i-1][j+1] == WATER){
                        world[i-1][j+1] = SAND;
                        world[i][j] = WATER;
                    }else{
                        world[i-1][j+1] = SAND;
                        world[i][j] = EMPTY;
                    }
                }
            }
           }
        }
    
    }
   }
}
   


void water_physics(int world[WIDTH][HEIGHT], bool frame){
    if (frame){
        
    for (int i = 0; i<WIDTH; i++){
        for (int j = HEIGHT - 1; j>0; j--){
           if (j< HEIGHT - 1 && i>0 && i<WIDTH - 1){
            if (world[i][j+1] == EMPTY && world[i][j] == WATER){
                world[i][j+1] = WATER;
                world[i][j] = EMPTY;
            }else{
            int a = rand();
            if (a%2 == 0){
                if (world[i+1][j] == EMPTY && world[i][j] == WATER){
                    int temp1 = i+1;
                    while(temp1<WIDTH && world[temp1][j] == EMPTY && temp1 < i + 6){
                       temp1++;
                    }
                    world[i][j] = EMPTY;
                    world[temp1 - 1][j] = WATER;
                }else if (world[i-1][j] == EMPTY && world[i][j] == WATER){
                
                    int temp2 = i - 1;
                    while(temp2>=0 && world[temp2][j] == EMPTY && temp2 > i - 6){
                        temp2--;
                    }        
                    world[temp2 + 1][j] = WATER;
                    world[i][j] = EMPTY;
                              
                
                }
              }else{
                if (world[i-1][j] == EMPTY && world[i][j] == WATER){ 
                    int temp2 = i - 1;
                    while(temp2>=0 && world[temp2][j] == EMPTY && temp2 > i - 6){
                        temp2--;
                    }
                    world[temp2 + 1][j] = WATER;
                    world[i][j] = EMPTY;
                    
                }else if(world[i+1][j] == EMPTY && world[i][j] == WATER){
                    int temp1 = i+1;
                    while(temp1< WIDTH && world[temp1][j] == EMPTY && temp1 < i + 6){
                       temp1++;
                    }
                    world[i][j] = EMPTY;
                    world[temp1 - 1][j] = WATER;
                    

                }
            }
                
            
           }
        }
    }
  }
   }else{
    
    for (int i = WIDTH; i>0; i--){
        for (int j = HEIGHT - 1; j>0; j--){
           if (j< HEIGHT - 1 && i>0 && i<WIDTH - 1){
            if (world[i][j+1] == EMPTY && world[i][j] == WATER){
                world[i][j+1] = WATER;
                world[i][j] = EMPTY;
            }else{
            int a = rand();
            if (a%2 == 0){
                if (world[i+1][j] == EMPTY && world[i][j] == WATER){
                    int temp1 = i+1;
                    while(temp1<WIDTH && world[temp1][j] == EMPTY && temp1 < i + 6){
                       temp1++;
                    }
                    world[i][j] = EMPTY;
                    world[temp1 - 1][j] = WATER;
                }else if (world[i-1][j] == EMPTY && world[i][j] == WATER){
                
                    int temp2 = i - 1;
                    while(temp2>=0 && world[temp2][j] == EMPTY && temp2 > i - 6){
                        temp2--;
                    }        
                    world[temp2 + 1][j] = WATER;
                    world[i][j] = EMPTY;
                              
                
                }
              }else{
                if (world[i-1][j] == EMPTY && world[i][j] == WATER){ 
                    int temp2 = i - 1;
                    while(temp2>=0 && world[temp2][j] == EMPTY && temp2 > i - 6){
                        temp2--;
                    }
                    world[temp2 + 1][j] = WATER;
                    world[i][j] = EMPTY;
                    
                }else if(world[i+1][j] == EMPTY && world[i][j] == WATER){
                    int temp1 = i+1;
                    while(temp1< WIDTH && world[temp1][j] == EMPTY && temp1 < i + 6){
                       temp1++;
                    }
                    world[i][j] = EMPTY;
                    world[temp1 - 1][j] = WATER;
                    

                }
            }
                
            
           }
        }
    }
  }
  }
}
    



void update_world(int world[WIDTH][HEIGHT], int selectedMaterial, Vector2 mousePos, int paintSize, bool mousedown, bool frame){
    int x = mousePos.x/4;
    int y = mousePos.y/4;

  if (mousedown){
    if (selectedMaterial == SAND){
        switch (paintSize){
            case 0:
            if (x >1 && x< WIDTH -1  && y > 1 && y <HEIGHT - 1){
              set_elements(world, paintSize, selectedMaterial, x, y);
            }
            break;
            case 1:
            if (x>2 && x<WIDTH - 2 && y>2 && y<HEIGHT - 2){
                set_elements(world, paintSize, selectedMaterial, x, y);
            }
            break;
            case 2:
            if (x>3 && x<WIDTH - 3 && y>3 && y<HEIGHT - 3){
                set_elements(world, paintSize, selectedMaterial, x, y);
            }
            default:
            break;
        }
        
    } else if (selectedMaterial == WATER){
        switch(paintSize){
            case 0:
            if (x >0 && x< WIDTH -1 && y > 1 && y <HEIGHT- 1){
              set_elements(world, paintSize, selectedMaterial, x, y);
            }
            break;
            case 1:
            if (x>2 && x<WIDTH - 2 && y>2 && y<HEIGHT - 2){
                set_elements(world, paintSize, selectedMaterial, x, y);
            }
            break;
            case 2:
            if (x>3 && x<WIDTH - 3 && y>3 && y<HEIGHT - 3){
                set_elements(world, paintSize, selectedMaterial, x, y);
            }
            default:
            break;
        }
    }
   }
   for (int i = 0;i<2; i++){
   water_physics(world, frame);
   sand_physics(world);
   }
   
}




int main(){

    SetTargetFPS(60);

    InitWindow(1280, 720, "Particle simulation");
    //init variables
    bool frame = true;
    srand(time(NULL));
    int paintSize = 0;
    int selectedMaterial = EMPTY;
    Vector2 mousePos;
    bool mouseDown;
    int world[WIDTH][HEIGHT] = {EMPTY};
    int a;
    //int count = 0;
    Color BROWN1 = {208, 165, 99, 255};
    Color BROWN2 = {240, 216, 165, 255};
    Color BROWN3 = {225, 189, 131, 255};
    Color sandColors[WIDTH][HEIGHT];
    for (int i = 0; i<WIDTH; i++){
        for (int j = 0; j<HEIGHT; j++){
            a = rand();
          if (a%3){
            sandColors[i][j] = BROWN3;
          }else if (a%10){
            sandColors[i][j] = BROWN2;
          }else{
            sandColors[i][j] = BROWN1;
          }
        }
    }
   // float velocity[WIDTH][HEIGHT] = {0};
    
    
    while(!WindowShouldClose()){
//update variables
   
   frame = !frame;
   material_selection(&selectedMaterial, world);
   Size_change(GetMouseWheelMove(), &paintSize);
   mousePos = GetMousePosition();
   mouseDown = IsMouseButtonDown(MOUSE_BUTTON_LEFT); 
   update_world(world, selectedMaterial, mousePos, paintSize, mouseDown, frame);

   
//draw the screen
    BeginDrawing();

    ClearBackground(BLACK);
    drawPixels(world, sandColors);
    DrawCircleLinesV(mousePos, circleRadius(paintSize), WHITE);
    DrawFPS(1255, 2);
    DrawText(TextFormat("Selected material: %s", materialNames[selectedMaterial]), 2, 2, 20, WHITE);
    DrawText(TextFormat("number of water: %d", count_water(world)), 1000, 35, 20, WHITE);
    EndDrawing();
    }

    CloseWindow();
    return 0;
}