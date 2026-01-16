#pragma once

#include <GLFW/glfw3.h>
#include "constants.h"
#include "open_gl_boilerplate.h"


void populate_grid_array(struct grid_element grid_array[NUMX][NUMY]) {
    for (int x = 0; x<NUMX; x++) {
       for (int y = 0; y<NUMY; y++){
           double mass = (x*y);
           grid_array[x][y] = grid_element {.x=x,.y=y+1, .mass=mass, .velx = 0, .vely = 0};
       }
    }
}


int main() {

    struct grid_element grid[NUMX][NUMY];

    populate_grid_array(grid);
    
    int ret = glfw_boilerplate(grid);
    if(ret!=0) return ret;
}
