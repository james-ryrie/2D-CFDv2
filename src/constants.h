
#pragma once

#define WINDOWX 800
#define WINDOWY 600

#define GRIDSIZE 8
#define NUMX (WINDOWX/GRIDSIZE)
#define NUMY (WINDOWY/GRIDSIZE)


static const float quad[] = {
/*v0*/ 0.0f, 0.0f,
/*v1*/ 1.0f, 0.0f,
/*v2*/ 0.0f, 1.0f,
/*v3*/ 1.0f, 1.0f
};


struct grid_element {
    int x; int y; //grid coordinates
    double mass; //Mass given in kg
    double velx; double vely; //Velocity in m/s
};

