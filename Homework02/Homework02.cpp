
#include <string.h>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdlib.h>
#include <iostream>

#include <math.h>
using namespace std;

struct vector3{
public:
    float x = 0.0;
    float y = 0.0;
    float z = 0.0;

    vector3(float x, float y, float z){
        this->x = x;
        this->y = y;
        this->z = z;
    }
};


bool mainCamera = true;

bool rotate_camera = false;
bool rotate_teapot = false;

float teapot_rot = 0.0;
float cam_rot = 0.0;

vector3 defaultCam(0, 0, 10);
vector3 teapotPos(0,0,0);

bool WireFrame= false;

const GLfloat light_ambient[]  = { 0.0f, 0.0f, 0.0f, 1.0f };
const GLfloat light_diffuse[]  = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat light_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat light_position[] = { 2.0f, 5.0f, 5.0f, 0.0f };

const GLfloat mat_ambient[]    = { 0.7f, 0.7f, 0.7f, 1.0f };
const GLfloat mat_diffuse[]    = { 0.8f, 0.8f, 0.8f, 1.0f };
const GLfloat mat_specular[]   = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat high_shininess[] = { 100.0f };


/* GLUT callback Handlers */

static void resize(int width, int height)
{
     double Ratio;

   if(width<=height)
            glViewport(0,(GLsizei) (height-width)/2,(GLsizei) width,(GLsizei) width);
    else
          glViewport((GLsizei) (width-height)/2 ,0 ,(GLsizei) height,(GLsizei) height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
	gluPerspective (50.0f,1,0.1f, 100.0f);
 }

static void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (mainCamera){
        if (rotate_camera){
            printf("%f\n", cam_rot);
            cam_rot = int(ceil((cam_rot + .01) * 100)) % int(2 * M_PI * 100);
            cam_rot /= 100;
            gluLookAt((defaultCam.x * cosf(cam_rot)) + (defaultCam.z * sinf(cam_rot)), defaultCam.y, (defaultCam.x * -sinf(cam_rot)) + (defaultCam.z * cosf(cam_rot)),teapotPos.x,teapotPos.y,teapotPos.z,0,1,0);
        }
        else{
            gluLookAt(defaultCam.x,defaultCam.y,defaultCam.z,0.0,0.0,0.0,0.0,1.0,0.0);
        }
    }
    else if (!mainCamera){
        gluLookAt(-5,10,-8,0.0,0.0,0.0,0.0,1.0,0.0);
    }


    if(WireFrame)
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);		//Draw Our Mesh In Wireframe Mesh
	else
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);		//Toggle WIRE FRAME

    // your code here
    glPushMatrix();
        //center is default camera position
        if (rotate_teapot){
            glTranslatef(defaultCam.x, defaultCam.y, defaultCam.z);
            glRotatef(teapot_rot += .05, 0, 1, 0);
            glTranslatef(-defaultCam.x, -defaultCam.y, -defaultCam.z);
        }
        else{/*
            glTranslatef(defaultCam.x, defaultCam.y, defaultCam.z);
            glRotatef(teapot_rot, 0, 1, 0);
            glTranslatef(-defaultCam.x, -defaultCam.y, -defaultCam.z);*/

        }

        glutSolidTeapot(1);
    glPopMatrix();

    glutSwapBuffers();
}

static void key(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 27 :
            break;
        case '1':
            mainCamera = !mainCamera;
            break;
        case '2':
            rotate_camera = false;
            rotate_teapot = !rotate_teapot;
            break;
        case '3':
            rotate_teapot = false;
            rotate_camera = !rotate_camera;
            break;
        case 'q':
            exit(0);
            break;
    }
}

void Specialkeys(int key, int x, int y)
{
    switch(key)
    {
    case GLUT_KEY_UP:
    break;
   }
  glutPostRedisplay();
}

static void idle(void)
{
    glutPostRedisplay();
}

static void init(void)
{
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

    //glEnable(GL_CULL_FACE);
    //glCullFace(GL_BACK);

    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);
}


/* Program entry point */

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);

    glutInitWindowSize(800,600);
    glutInitWindowPosition(10,10);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    glutCreateWindow("GLUT Shapes");
    init();
    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(key);
    glutSpecialFunc(Specialkeys);

    glutIdleFunc(idle);
    glutMainLoop();

    return EXIT_SUCCESS;
}
