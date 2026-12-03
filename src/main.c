#include "raylib.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define WIDTH 320
#define HEIGHT 180 

enum materials {
   EMPTY,
   SAND,
   WATER,
   WOOD,
   ACID
};


const float  gravity = 0.2f;

typedef struct
{
    int material;
    Color colour;
    float velocity;
    int acidRes;
}cell;

cell nothing;

cell world[WIDTH][HEIGHT];

Color acid = {137,255,0, 255};
Color wood = {169, 116, 63, 255};
Color waterColor = {41, 152, 209, 255};    

const char *materialNames[5] = {
    "ERASER",
    "SAND",
    "WATER",
    "WOOD",
    "ACID"
};

    bool Acid = false;
    bool Water = false;
    bool Sand = false;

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




void material_selection(int *selectedMaterial){
   if (IsKeyPressed(KEY_ONE)){
    *selectedMaterial = SAND;
   }else if(IsKeyPressed(KEY_TWO)){
    *selectedMaterial = WATER;
   }else if (IsKeyPressed(KEY_THREE)){
    *selectedMaterial = WOOD;
   }else if (IsKeyPressed(KEY_FOUR)){
    *selectedMaterial = ACID;
   }else if (IsKeyPressed(KEY_E)){
    *selectedMaterial = EMPTY;
   }else if (IsKeyPressed(KEY_R)){
      for (int i = 0; i<WIDTH; i++){
        for (int j = 0; j<HEIGHT; j++){
            world[i][j].material = EMPTY;
        }
      }
   }
}



void update_image(Image *img){
   for (int i = 0; i<WIDTH; i++){
        for (int j = 0; j<HEIGHT; j++){
            if (world[i][j].material!=EMPTY){
                ImageDrawPixel(img, i, j, world[i][j].colour);
            }else{
                ImageDrawPixel(img, i, j, BLACK);
            }
        }
    }
}


bool is_inside_area(int x, int y, Vector2 mousePos, float rx, float ry){

    float a = (float)x - mousePos.x/4;
    float b = (float)y - mousePos.y/4;
    return ((a*a)/(rx*rx) + (b*b)/(ry*ry))<=0.1f;
  
}


void set_elements(int paintSize, int selectedMaterial, int x, int y, Color sandColors[3], Vector2 mousePos){
 for (int i = 0; i<WIDTH; i++){ 
    for (int j = 0; j<HEIGHT; j++){
        if (is_inside_area(i, j, mousePos, circleRadius(paintSize) + 2, circleRadius(paintSize) - 3)){
        int temp = rand();
        if (temp%2 == 0){
          if (selectedMaterial == SAND){  
           world[i][j].material = selectedMaterial;
           int a = rand();
           if (a%2 == 0){
            world[i][j].velocity = 1.0f;
           }else{
            world[i][j].velocity = 2.0f;
           }
           world[i][j].acidRes = 10;
           if (a%3){
                world[i][j].colour = sandColors[0];
                }else if (a%10){
                world[i][j].colour = sandColors[1];
                }else{
                world[i][j].colour = sandColors[2];
                }
          }else if(selectedMaterial == WATER){
            int a = rand();
            if (a%2 == 0){
                world[i][j].velocity = 1.0f;
            }else{
                world[i][j].velocity = 2.0f;
            }
            world[i][j].material = selectedMaterial;
            world[i][j].colour = waterColor;
          }else if(selectedMaterial == ACID){
            int a = rand();
            if (a%2 == 0){
                world[i][j].velocity = 1.0f;
            }else{
                world[i][j].velocity = 2.0f;
            }
            world[i][j].material = selectedMaterial;
            world[i][j].colour = acid;
          }
        
       }
       if (selectedMaterial == WOOD){
        world[i][j].material = WOOD;
        world[i][j].colour = wood;
        world[i][j].acidRes = 20;
       }else if (selectedMaterial == EMPTY){
        world[i][j].material = EMPTY;
        world[i][j].colour = BLACK;
        world[i][j].velocity = 0.0f;
       }
    }
         
    }
 }
            
}





void Corrosion(){
    for (int i = 1; i<WIDTH - 1; i++){
        for (int j = 0; j<HEIGHT - 1; j++){
            if (world[i][j].material == ACID){
               if (world[i][j+1].material == WOOD || world[i][j+1].material == SAND){
                world[i][j+1].acidRes -= 1;
                 if (world[i][j+1].acidRes < 0){
                    world[i][j+1] = nothing;
                    world[i][j].velocity = 2.0f;
                 }
               }
               if (world[i-1][j].material == WOOD || world[i-1][j].material == SAND ){
                world[i-1][j].acidRes -= 1;
                if (world[i-1][j].acidRes <0){
                    world[i-1][j] = nothing;
                    world[i][j].velocity = 2.0f;
                }
               }
               if (world[i+1][j].material == WOOD || world[i+1][j].material == SAND){
                world[i+1][j].acidRes -= 1;
                if (world[i+1][j].acidRes<0){
                    world[i+1][j] = nothing;
                    world[i][j].velocity = 2.0f;
                }
               }
            }
        }
    }
}

void sand_physics(){
    for (int i = 1; i<WIDTH - 1; i++){
    for (int j = HEIGHT - 2; j>=0; j--){           //handling falling from bottom up 
        if (world[i][j].material == SAND ){
         int nextpos = (int)world[i][j].velocity + j;
         int a = j + 1;
        if ( world[i][j+1].material == EMPTY || world[i][j+1].material == WATER){
         while(a+1 < HEIGHT && a < nextpos && (world[i][a+1].material == EMPTY || world[i][a+1].material == WATER)){
                    a++;
            }
            if (world[i][a].material == WATER){
                cell temp;
                temp = world[i][a];
                world[i][a] = world[i][j];
                world[i][j] = temp;
                if (world[i][a].velocity > 2.0f){
                  world[i][a].velocity -= 0.1f; 
                }
            }else if (world[i][a].material == EMPTY){
            cell temp;
            temp = world[i][a];
            world[i][a] = world[i][j];
            if (world[i][a].velocity <10.0f){
            world[i][a].velocity += gravity;
            }
            world[i][j] = temp;
            world[i][j].velocity = 0.0f;
            }
           }else{
            int num = rand();
            if (num%2 == 0){
                if (world[i-1][j+1].material == EMPTY || world[i-1][j+1].material == WATER){
                    int b = j + 1;
                    int a = i - 1;
                    int nextposA = i - (int)world[i][j].velocity;
                    int nextposB = (int)world[i][j].velocity + j;
                    while(a - 1 >= 0 && b + 1 < HEIGHT && a > nextposA && b < nextposB && (world[a-1][b+1].material == EMPTY || world[a-1][b+1].material == WATER)){
                        a--;
                        b++;
                    }
                    if (world[a][b].material == WATER){
                    cell temp;
                    temp = world[a][b];
                    world[a][b] = world[i][j];
                    world[i][j] = temp;
                    if(world[a][b].velocity > 1.0f){
                    world[a][b].velocity -= 0.2f;
                    }
                    }else if (world[a][b].material == EMPTY){
                      cell temp;
                      temp = world[a][b];
                      world[a][b] = world[i][j];
                      world[i][j] = temp;
                      if(world[a][b].velocity > 1.0f){
                      world[a][b].velocity -=0.2f;
                      }
                    }
                }else if (world[i+1][j+1].material == EMPTY || world[i+1][j+1].material == WATER){
                    int a = i + 1;
                    int b = j + 1;
                    int nextposA = (int)world[i][j].velocity + i;
                    int nextposB = (int)world[i][j].velocity + j;
                    while(a + 1<WIDTH && b + 1<HEIGHT && a< nextposA && b<nextposB && (world[a+1][b+1].material == EMPTY|| world[a+1][b+1].material == WATER)){
                        a++;
                        b++;
                    }
                    if (world[a][b].material == WATER){
                        cell temp;
                        temp = world[a][b];
                        world[a][b] = world[i][j];
                        world[i][j] = temp;
                        if(world[a][b].velocity > 1.0f){
                        world[a][b].velocity -=0.2f;
                        }
                    }else if (world[a][b].material == EMPTY){
                    cell temp;
                    temp = world[a][b];
                    world[a][b] = world[i][j];
                    world[i][j] = temp;
                    if(world[a][b].velocity > 1.0f){
                    world[a][b].velocity -=0.2f;
                    }
                    world[i][j].velocity = 0.0f;
                    }
                }
            }else{
                if (world[i+1][j+1].material == EMPTY || world[i+1][j+1].material == WATER){
                    int a = i + 1;
                    int b = j + 1;
                    int nextposA = (int)world[i][j].velocity + i;
                    int nextposB = (int)world[i][j].velocity + j;
                    while(a+1<WIDTH && b+1<HEIGHT && a<nextposA && b<nextposB && (world[a+1][b+1].material == EMPTY|| world[a+1][b+1].material == WATER)){
                        a++;
                        b++;
                    }
                    if (world[a][b].material == WATER){
                        cell temp;
                        temp = world[a][b];
                        world[a][b] = world[i][j];
                        world[i][j] = temp;
                        if(world[a][b].velocity > 1.0f){
                        world[a][b].velocity -=0.2f;
                        }
                    }else if (world[a][b].material == EMPTY){
                    cell temp;
                    temp = world[a][b];
                    world[a][b] = world[i][j];
                    world[i][j] = temp;
                    if(world[a][b].velocity > 1.0f){
                    world[a][b].velocity -=0.2f;
                    }
                    world[i][j].velocity = 0.0f;
                    }
                }else if (world[i-1][j+1].material == EMPTY || world[i-1][j+1].material == WATER){
                    int b = j + 1;
                    int a = i - 1;
                    int nextposA = i - (int)world[i][j].velocity;
                    int nextposB = (int)world[i][j].velocity + j;
                    while(a - 1>=0  && b+1<HEIGHT && b<nextposB && a > nextposA && (world[a-1][b+1].material == EMPTY || world[a-1][b+1].material == WATER)){
                        a--;
                        b++;
                    }
                    if (world[a][b].material == WATER){
                    cell temp;
                    temp = world[a][b];
                    world[a][b] = world[i][j];
                    world[i][j] = temp;
                    if(world[a][b].velocity > 1.0f){
                    world[a][b].velocity -= 0.2f;
                    }
                    }else if (world[a][b].material == EMPTY){
                      cell temp;
                      temp = world[a][b];
                      world[a][b] = world[i][j];
                      world[i][j] = temp;
                      if(world[a][b].velocity > 1.0f){
                      world[a][b].velocity -=0.2f;
                      }
                      world[i][j].velocity = 0.0f;
                    }
                }
            }
           }
        }
    
    }
   }
}

void liquid_diagonal_first_left(int i, int j, int type){
if (world[i][j].material == type && world[i-1][j+1].material == EMPTY){
   int a = i - 1;
   int b = j + 1;
   int nextposA = i - (int)world[i][j].velocity;
   int nextposB = (int)world[i][j].velocity + j;
   while(a - 1>=0 && b + 1<HEIGHT && world[a-1][b+1].material == EMPTY && a>nextposA && b<nextposB) {
    a--;
    b++;
   }
   if (world[a][b].material == EMPTY){
      cell temp = world[a][b];
      world[a][b] = world[i][j];
      world[i][j] = temp;
      if (world[a][b].velocity <10.0f){
        world[a][b].velocity += gravity + 0.2f;
      }
   }
 }else if (world[i][j].material == type && world[i+1][j+1].material == EMPTY){
    int a = i + 1;
    int b = j + 1;
    int nextposA = (int)world[i][j].velocity + i;
    int nextposB =(int)world[i][j].velocity + j;
    while(a+1<WIDTH && b+1<HEIGHT && world[a+1][b+1].material == EMPTY && a<nextposA && b<nextposB){
        a++;
        b++;
    }
    if (world[a][b].material == EMPTY){
       cell temp = world[a][b];
       world[a][b] = world[i][j];
       world[i][j] = temp;
       if (world[a][b].velocity <10.0f){
        world[a][b].velocity +=gravity + 0.2f;
       }
    }
 }
}

void liquid_diagonal_first_right(int i, int j, int type){
if (world[i][j].material == type  && world[i+1][j+1].material == EMPTY){
    int a = i + 1;
    int b = j + 1;
    int nextposA = (int)world[i][j].velocity + i;
    int nextposB =(int)world[i][j].velocity + j;
    while(a+1<WIDTH && b+1<HEIGHT && world[a+1][b+1].material == EMPTY && a<nextposA && b<nextposB) {
        a++;
        b++;
    }
    if (world[a][b].material == EMPTY){
       cell temp = world[a][b];
       world[a][b] = world[i][j];
       world[i][j] = temp;
       if (world[a][b].velocity <10.0f){
        world[a][b].velocity +=gravity + 0.2f;
       }
    }
 }else if (world[i][j].material == type && world[i-1][j+1].material == EMPTY){
    int a = i - 1;
   int b = j + 1;
   int nextposA = i - (int)world[i][j].velocity;
   int nextposB = (int)world[i][j].velocity + j;
   while(a - 1>=0 && b + 1<HEIGHT && world[a-1][b+1].material == EMPTY && a>nextposA && b<nextposB) {
    a--;
    b++;
   }
   if (world[a][b].material == EMPTY){
      cell temp = world[a][b];
      world[a][b] = world[i][j];
      world[i][j] = temp;
      if (world[a][b].velocity <10.0f){
        world[a][b].velocity += gravity + 0.2f;
      }
   }
 }  
}


void liquid_left(int type){
 for (int i = WIDTH - 1; i>0; i--){
        for (int j = HEIGHT - 1; j>=0; j--){
           if (j< HEIGHT - 1 && i>0 && i<WIDTH - 1){
             if (world[i][j+1].material == EMPTY && world[i][j].material == type){
                int nextpos = (int)world[i][j].velocity + j; 
                int x = j + 1;
                while(x<nextpos && x+1<HEIGHT && world[i][x+1].material == EMPTY){
                    x++;
                }
                if (world[i][x].material == EMPTY){
                cell temp = world[i][x];
                world[i][x] = world[i][j];
                world[i][j] = temp;
                if (world[i][x].velocity < 10.0f){
                world[i][x].velocity += gravity + 0.1f;
                }
            }
                
            }else if (world[i][j].material == type && (world[i-1][j+1].material == EMPTY || world[i+1][j+1].material == EMPTY)){
            int a = rand();
            if (a%2 == 0){
                liquid_diagonal_first_left(i, j, type);
            }else{
                liquid_diagonal_first_right(i, j, type);
            }
            }else{
            if (world[i][j].material == type){
            int a = rand();
            if (a%2 == 0){
                if (world[i+1][j].material == EMPTY && world[i][j].material == type){
                    int temp1 = i+1;
                    int nextpos = (int)world[i][j].velocity + i;
                    while(temp1+1<WIDTH && world[temp1+1][j].material == EMPTY && temp1 < nextpos){
                       temp1++;
                    }
                    if (world[temp1][j].material == EMPTY){
                    cell temp = world[temp1][j];
                    world[temp1][j] = world[i][j];
                    world[i][j] = temp;
                    if (world[temp1][j].velocity > 1.05f){
                    world[temp1][j].velocity -= 0.05f;
                    }
                }
                }else if (world[i-1][j].material == EMPTY && world[i][j].material == type){
                    int nextpos = i - (int)world[i][j].velocity;
                    int temp2 = i - 1;
                    while(temp2-1>0 && world[temp2-1][j].material == EMPTY && temp2 > nextpos){
                        temp2--;
                    }
                    if (world[temp2][j].material == EMPTY){        
                    cell temp = world[temp2][j];
                    world[temp2][j] = world[i][j];
                    world[i][j] = temp;
                    if (world[temp2][j].velocity > 1.05f){          
                    world[temp2][j].velocity -=0.05f;
                    }
                }
                }
              }else{
                if (world[i-1][j].material == EMPTY && world[i][j].material == type){
                    int nextpos = i - (int)world[i][j].velocity;
                    int temp2 = i - 1;
                    while(temp2-1>0 && world[temp2-1][j].material == EMPTY && temp2 > nextpos){
                        temp2--;
                    }
                    if (world[temp2][j].material == EMPTY){        
                    cell temp = world[temp2][j];
                    world[temp2][j] = world[i][j];
                    world[i][j] = temp;
                    if (world[temp2][j].velocity > 1.05f){          
                    world[temp2][j].velocity -=0.05f;
                    }
                }

                }else if(world[i+1][j].material == EMPTY && world[i][j].material == type){
                    int temp1 = i+1;
                    int nextpos = (int)world[i][j].velocity + i;
                    while(temp1+1<WIDTH && world[temp1+1][j].material == EMPTY && temp1 < nextpos){
                       temp1++;
                    }
                    if (world[temp1][j].material == EMPTY){
                    cell temp = world[temp1][j];
                    world[temp1][j] = world[i][j];
                    world[i][j] = temp;
                    if (world[temp1][j].velocity > 1.05f){
                    world[temp1][j].velocity -= 0.05f;
                    }
                }

                }
            }
                
            
           }
        }
        }
    }
  }
}




void liquid_right(int type){
    for (int i = 0; i<WIDTH; i++){
        for (int j = HEIGHT - 1; j>=0; j--){
           if (j< HEIGHT - 1 && i>0 && i<WIDTH - 1){
            if (world[i][j+1].material == EMPTY && world[i][j].material == type){
                int nextpos = (int)world[i][j].velocity + j; 
                int x = j + 1;
                while(x<nextpos && x+1<HEIGHT && world[i][x+1].material == EMPTY){
                    x++;
                }
                if (world[i][x].material == EMPTY){
                cell temp = world[i][x];
                world[i][x] = world[i][j];
                world[i][j] = temp;
                if (world[i][x].velocity < 10.0f){
                world[i][x].velocity += gravity + 0.1f;
                }
               }
                
            }else{
            if (world[i][j].material == type){       //janky optimization to not do rdn even if the cell is empty
            int a = rand();
            if (a%2 == 0){
                if (world[i+1][j].material == EMPTY && world[i][j].material == type){
                    int temp1 = i+1;
                    int nextpos = (int)world[i][j].velocity + i;
                    
                    while(temp1+1<WIDTH && world[temp1+1][j].material == EMPTY && temp1 < nextpos){
                       temp1++;
                    }
                    if (world[temp1][j].material == EMPTY){
                    cell temp = world[temp1][j];
                    world[temp1][j] = world[i][j];
                    world[i][j] = temp;
                    if (world[temp1][j].velocity > 1.05f){
                    world[temp1][j].velocity -= 0.05f;
                    }
                  }
                }else if (world[i-1][j].material == EMPTY && world[i][j].material == type){
                    int nextpos = i - (int)world[i][j].velocity;
                    int temp2 = i - 1;
                    while(temp2-1>0 && world[temp2-1][j].material == EMPTY && temp2 > nextpos){
                        temp2--;
                    }
                    if (world[temp2][j].material == EMPTY){       
                    cell temp = world[temp2][j];
                    world[temp2][j] = world[i][j];
                    world[i][j] = temp;
                    if (world[temp2][j].velocity > 1.05f){          
                    world[temp2][j].velocity -=0.05f;
                    }
                   }
                }
              }else{
                if (world[i-1][j].material == EMPTY && world[i][j].material == type){
                    int nextpos = i - (int)world[i][j].velocity;
                    int temp2 = i - 1;
                    while(temp2-1>0 && world[temp2-1][j].material == EMPTY && temp2 > nextpos){
                        temp2--;
                    }
                    if (world[temp2][j].material == EMPTY){        
                    cell temp = world[temp2][j];
                    world[temp2][j] = world[i][j];
                    world[i][j] = temp;
                    if (world[temp2][j].velocity > 1.05f){          
                    world[temp2][j].velocity -=0.05f;
                    }
                }

                }else if(world[i+1][j].material == EMPTY && world[i][j].material == type){
                    int temp1 = i+1;
                    int nextpos = (int)world[i][j].velocity + i;
                    while(temp1+1<WIDTH && world[temp1+1][j].material == EMPTY && temp1 < nextpos){
                       temp1++;
                    }
                    if (world[temp1][j].material == EMPTY){
                    cell temp = world[temp1][j];
                    world[temp1][j] = world[i][j];
                    world[i][j] = temp;
                    if (world[temp1][j].velocity > 1.05f){
                    world[temp1][j].velocity -= 0.05f;
                    }
                }

                }
            }
                
            
           }
        }
        }
    }
  }
}

void liquid_physics(bool frame, int type){
    if (frame){
   liquid_right(type);
   }else{
    liquid_left(type);
  }
}
    



void update_world(int selectedMaterial, Vector2 mousePos, int paintSize, bool mousedown, bool frame, Color sandColors[3]){
    int x = mousePos.x/4;
    int y = mousePos.y/4;

  if (mousedown){
    
        switch (paintSize){
            case 0:
            if (x >1 && x< WIDTH -1  && y > 1 && y <HEIGHT - 1){
              set_elements(paintSize, selectedMaterial, x, y, sandColors, mousePos);
              if(selectedMaterial == SAND){
                Sand = true;
              }else if (selectedMaterial == WATER){
                Water = true;
              }else if (selectedMaterial == ACID){
                Acid = true;
              }
            }
            break;
            case 1:
            if (x>2 && x<WIDTH - 2 && y>2 && y<HEIGHT - 2){
                set_elements(paintSize, selectedMaterial, x, y, sandColors, mousePos);
                if(selectedMaterial == SAND){
                Sand = true;
              }else if (selectedMaterial == WATER){
                Water = true;
              }else if (selectedMaterial == ACID){
                Acid = true;
              }
            }
            break;
            case 2:
            if (x>3 && x<WIDTH - 3 && y>3 && y<HEIGHT - 3){
                set_elements(paintSize, selectedMaterial, x, y, sandColors, mousePos);
                if(selectedMaterial == SAND){
                Sand = true;
              }else if (selectedMaterial == WATER){
                Water = true;
              }else if (selectedMaterial == ACID){
                Acid = true;
              }
            }
            default:
            break;
        }
        
    
   }
   if (Water){
   liquid_physics(frame, WATER);
   }
   if (Acid){
    liquid_physics(frame, ACID);
    Corrosion();
   }
   if (Sand){
   sand_physics();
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
    //int count = 0;
    Color BROWN1 = {208, 165, 99, 255};
    Color BROWN2 = {240, 216, 165, 255};
    Color BROWN3 = {225, 189, 131, 255};
    Color sandColors[3] = {BROWN3, BROWN2, BROWN1};
    Image img = GenImageColor(WIDTH, HEIGHT, BLACK);
    Texture2D tex = LoadTextureFromImage(img);
    
    while(!WindowShouldClose()){
//update variables
   
   frame = !frame;
   material_selection(&selectedMaterial);
   Size_change(GetMouseWheelMove(), &paintSize);
   mousePos = GetMousePosition();
   mouseDown = IsMouseButtonDown(MOUSE_BUTTON_LEFT); 
   update_world(selectedMaterial, mousePos, paintSize, mouseDown, frame, sandColors);
   update_image(&img);

   
//draw the screen
    BeginDrawing();

    ClearBackground(BLACK);
    UpdateTexture(tex, img.data);
    DrawTextureEx(tex, (Vector2){0, 0}, 0.0f, 4.0f, WHITE);
    DrawEllipseLinesV(mousePos, circleRadius(paintSize) + 2,circleRadius(paintSize) - 3, WHITE);
    DrawFPS(1255, 2);
    DrawText(TextFormat("Selected material: %s", materialNames[selectedMaterial]), 2, 2, 20, WHITE);
    EndDrawing();
    }
    UnloadTexture(tex);
    UnloadImage(img);
    CloseWindow();
    return 0;
};