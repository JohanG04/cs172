/**
*   CSCI 170 Project 6 - Animation
*   Johan Gonzalez
**/

#include <SOIL.h>

#include <string.h>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <math.h>

#define PI 3.14159

using namespace std;

bool WireFrame= false;

const GLfloat light_ambient[]  = { 0.0f, 0.0f, 0.0f, 1.0f };
const GLfloat light_diffuse[]  = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat light_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat light_position[] = { 2.0f, 5.0f, 5.0f, 0.0f };

const GLfloat mat_ambient[]    = { 0.7f, 0.7f, 0.7f, 1.0f };
const GLfloat mat_diffuse[]    = { 0.8f, 0.8f, 0.8f, 1.0f };
const GLfloat mat_specular[]   = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat high_shininess[] = { 100.0f };


float Wwidth,Wheight;
float mouseX = 0.0, mouseY = 0.0;
int numbOfClicks = 0;
const int MAX_CLICKS = 6;

//Background Variables
enum BackgroundState{
    NONE,
    SCROLLLEFT,
    SCROLLRIGHT
};

BackgroundState current_bg_state = NONE;
float Xmax = 0.5, Xmin = 0.0, Ymax = 1.0, Ymin = 0.0;
float background_step = .0001;

//Character Variables
enum CharacterState{
    IDLE,
    WALK
};

CharacterState current_state = IDLE;
float character_movement_iterator = 1.0;
float character_step = 0.0;
float character_anim_progress = 0.0;
int current_char_frame = 1;
int idleFrames = 4;
int walkFrames = 6;
float CharXmax = (1.0/idleFrames), CharXmin = 0.0, CharYmax = 1.0, CharYmin = 0.0;
float CharXpos = 0.0, CharYpos = 0.0;
float CharStartX = 0.0, CharStartY = 0.0;


//Textures
GLuint background = 1;
GLuint char_Idle = 2;
GLuint char_Walk = 3;
/* GLUT callback Handlers */


static void resize(int width, int height)
{
     double Ratio;

     Wwidth = (float)width;
     Wheight = (float)height;

     Ratio= (double)width /(double)height;

    glViewport(0,0,(GLsizei) width,(GLsizei) height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

	gluPerspective (45.0f,Ratio,0.1f, 100.0f);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

 }

void textureLoader(char* filename, GLuint texID){
    glEnable(GL_TEXTURE_2D);
    glGenTextures(1, &texID);

    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glBindTexture(GL_TEXTURE_2D, texID);

    int width, height;
    unsigned char* image;

    image = SOIL_load_image(filename, &width, &height, 0, SOIL_LOAD_RGB);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image);

    if (!image){
        printf("file did not load");
        return;
    }

    SOIL_free_image_data(image);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

void drawQuad(float size,float Xmin, float Xmax, float Ymin, float Ymax, float z){
    glBegin(GL_QUADS);
        //Top Left
        glNormal3d(0.0, 0.0, 1.0);
        glTexCoord2f(Xmin,Ymin);
        glVertex3d(-size, size, 0);
        //Bottom Left
        glNormal3d(0.0, 0.0, 0.0);
        glTexCoord2f(Xmin,Ymax);
        glVertex3d(-size, -size, 0);
        //Bottom Right
        glNormal3d(0.0, 0.0, 1.0);
        glTexCoord2f(Xmax,Ymax);
        glVertex3d(size, -size, 0);
        //Top Right
        glNormal3d(0.0, 0.0, 1.0);
        glTexCoord2f(Xmax,Ymin);
        glVertex3d(size, size, 0);

    glEnd();
}

void scrollBackground(){
    Xmin += background_step;
            Xmax += background_step;

            if (Xmin > 1.0){
                Xmin = 0.0;
                Xmax = 0.5;
            }
    /*
    switch(current_bg_state){
        case(SCROLLRIGHT):
            Xmin += background_step;
            Xmax += background_step;

            if (Xmin > 1.0){
                Xmin = 0.0;
                Xmax = 0.5;
            }
            break;
        case(SCROLLLEFT):
            Xmin -= background_step;
            Xmax -= background_step;

            if (Xmax < 0.0){
                Xmin = 0.5;
                Xmax = 1.0;
            }
            break;
    }
    */

    //printf("Xmin: %f\tXmax: %f\n", Xmin, Xmax);
}


void animateCharacter(){
    character_anim_progress += character_step;
    if (character_anim_progress > 1.0){
        //reset the animation to the beginning
        character_anim_progress = 0.0;
        current_char_frame = 1;
    }

    switch(current_state){
        case(IDLE):
            glBindTexture(GL_TEXTURE_2D, char_Idle);
            if (character_anim_progress > float(current_char_frame - 1.0)/idleFrames){
                current_char_frame += 1;
            }

            CharXmax = float(current_char_frame)/idleFrames;
            CharXmin = float(current_char_frame - 1.0)/idleFrames;

            printf("AnimProgress: %f\tXmax: %f\tXmin: %f\n", character_anim_progress, CharXmax, CharXmin);

            break;
        case(WALK):
            glBindTexture(GL_TEXTURE_2D, char_Walk);
            if (character_anim_progress > float(current_char_frame - 1.0)/walkFrames){
                current_char_frame += 1;
            }

            CharXmax = float(current_char_frame)/walkFrames;
            CharXmin = float(current_char_frame - 1.0)/walkFrames;

            printf("AnimProgress: %f\tXmax: %f\tXmin: %f\n", character_anim_progress, CharXmax, CharXmin);

            break;
    }
}

void resetCharacterAnim(){
    character_anim_progress = 0.0;
    current_char_frame = 1;
}

//Handle character movement to mouse click
void characterMoveTo(){
    if (character_movement_iterator >= 1.0){
        //if the character has reached the target position (iterator has reached 1), set state to IDLE
        resetCharacterAnim();
        background_step = 0.0;
        current_state = IDLE;
        //current_bg_state = NONE;
        return;
    }

    //Handle character movement when iterator has not completed.
    //Character must move towards mouseX and mouse Y position
    character_movement_iterator += .001;

    CharXpos = (CharStartX * (1 - character_movement_iterator)) + mouseX * character_movement_iterator;
    CharYpos = (CharStartY * (1 - character_movement_iterator)) + mouseY * character_movement_iterator;
    if(CharXpos < mouseX){
        current_bg_state = SCROLLRIGHT;
    }
    else{
        current_bg_state = SCROLLLEFT;
    }

}

static void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(0,0,10.0,0.0,0.0,0.0,0.0,1.0,100.0);

    if(WireFrame)
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);		//Draw Our Mesh In Wireframe Mesh
	else
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);		//Toggle WIRE FRAME

 // your code here
    //DRAW PARALLAX BACKGROUND
    //scrollBackgroundLeft();

    glPushMatrix();
        //Move the Character to the mouseX and mouse Y position
        //Change the Characters Animation depending on state
        characterMoveTo();
        animateCharacter();
        glTranslatef(CharXpos,CharYpos,0);
        drawQuad(.5,CharXmin, CharXmax, CharYmin, CharYmax, 1);
    glPopMatrix();

    glPushMatrix();
        //Scroll the background depending on state
        scrollBackground();
        glBindTexture(GL_TEXTURE_2D, background);
        drawQuad(6,Xmin, Xmax, Ymin, Ymax, -1);
    glPopMatrix();

    glutSwapBuffers();
}


static void key(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 27 :
        case 'q':
            exit(0);
            break;

	  case 'w':
		WireFrame =!WireFrame;
	       break;
    }
}

void Specialkeys(int key, int x, int y)
{
    switch(key)
    {
    case GLUT_KEY_RIGHT:

    break;

     case GLUT_KEY_LEFT:

    break;
   }
  glutPostRedisplay();
}


static void idle(void)
{
    // Use parametric equation with t increment for xpos and y pos
    // Don't need a loop
     glutPostRedisplay();
}



void mouse(int btn, int state, int x, int y){

    float scale = 54*(Wwidth/Wheight);

   //  printf(" original %d %d \n", x,y);
    switch(btn){
        case GLUT_LEFT_BUTTON:

        if(state==GLUT_DOWN){

               // get new mouse coordinates for x,y
               // use scale to match right
              if(numbOfClicks < MAX_CLICKS)
                {
                    mouseX = (x - (Wwidth/2))/scale; // Get the mouse x and y coordinate, and translate based on origin.
                    mouseY = ((Wheight/2) - y)/scale;


                    CharStartX = CharXpos;
                    CharStartY = CharYpos;

                    background_step = (mouseX - CharStartX)/10000;

                    current_state = WALK;
                    character_movement_iterator = 0.0;
                    resetCharacterAnim();

                }
             }
            break;

        case GLUT_MIDDLE_BUTTON:
        break;

        case GLUT_RIGHT_BUTTON:
        break;
    }
  glutPostRedisplay();
};



static void init(void)
{
    glEnable(GL_CULL_FACE);
    //glCullFace(GL_BACK);

    glClearColor(0.5f, 0.5f, 1.0f, 0.0f);                 // assign a color you like

    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);

    glEnable(GL_DEPTH_TEST);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    glShadeModel(GL_SMOOTH);

    glLightfv(GL_LIGHT0, GL_AMBIENT,  light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    glMaterialfv(GL_FRONT, GL_AMBIENT,   mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,   mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR,  mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, high_shininess);

    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);

    textureLoader("images/background.png", background);
    textureLoader("images/Owlet_Idle.png", char_Idle);
    textureLoader("images/Owlet_Walk.png", char_Walk);
    //printf("%f", Xmin);
}

/* Program entry point */

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);

    glutInitWindowSize(800,600);
    glutInitWindowPosition(0,0);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    glutCreateWindow("Project 6 - Animation");
    init();
    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(key);
    glutSpecialFunc(Specialkeys);

    glutIdleFunc(idle);

    glutMainLoop();

    return EXIT_SUCCESS;
}
