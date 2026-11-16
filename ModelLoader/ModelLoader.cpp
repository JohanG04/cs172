/**
    Name: Johan Gonzalez
    ID: 301301300
    Class: CSCI 172
    Project Name: Project #4 - Skybox
**/


#include <SOIL.h>

#include <string.h>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <GL/gl.h>
#include <GL/glext.h>
#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

#include <math.h>

using namespace std;

enum images{
    ROCKWALL,
    CUBEMAP,
    IMAGE_LAST
};

struct vector3D{
    float x = 0.0;
    float y = 0.0;
    float z = 0.0;
};

//Models Object

class model{
    private:
        vector3D* verticies;
        vector3D* textures;
        vector3D* normals;
        vector3D* faces;

    public:
        int vcount = 0;
        int ncount = 0;
        int tcount = 0;
        int fcount = 0;
        void insert_vertex(float x, float y, float z);
        void insert_texture(float x, float y, float z);
        void insert_normal(float x, float y, float z);
        void insert_face(int vx, int vtx, int vnx, int vy, int vty, int vny, int vz, int vtz, int vnz); // face is described as three points v/vt/vn
        void draw();
        int v, t, n, f;

        void set_counts(int vs, int ts, int ns, int fs){
            vcount = vs;
            tcount = ts;
            ncount = ns;
            fcount = fs;
            verticies = new vector3D[vcount];
            textures = new vector3D[tcount];
            normals = new vector3D[ncount];
            faces = new vector3D[fcount * 3];   //for tris, using GL_TRIANGLES for drawing};
        }

        model(){
            v = 0;
            n = 0;
            t = 0;
            f = 0;

        }
        ~model(){
            delete[] verticies;
            delete[] textures;
            delete[] normals;
            delete[] faces;
        }

        void print_v(){for (int i = 0; i < vcount; i++){printf("%f, %f, %f\n", verticies[i].x, verticies[i].y, verticies[i].z);}}

};

bool WireFrame= false;

const GLfloat light_ambient[]  = { 0.0f, 0.0f, 0.0f, 1.0f };
const GLfloat light_diffuse[]  = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat light_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat light_position[] = { 2.0f, 5.0f, 5.0f, 0.0f };

const GLfloat mat_ambient[]    = { 0.7f, 0.7f, 0.7f, 1.0f };
const GLfloat mat_diffuse[]    = { 0.8f, 0.8f, 0.8f, 1.0f };
const GLfloat mat_specular[]   = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat high_shininess[] = { 100.0f };

//Amount of Images loaded with IDs
GLuint* texID = new GLuint[IMAGE_LAST];

model myEle;

//MODEL
float model_rot_speed = 5.0;
vector3D model_rot;

//SKYBOX
float skybox_rot_speed = 1.0;
vector3D skybox_rot;

//SCENE
float scene_zoom = 1.0;
float zoom_amount = 1.1;

//CAMERA
float cam_speed = .5;
vector3D camera_pos;


void model::insert_vertex(float x, float y, float z){
    //printf("%f, %f, %f\n", x, y, z);
    verticies[v].x = x;
    verticies[v].y = y;
    verticies[v].z = z;
    v ++;
}

void model::insert_texture(float x, float y, float z){
    //printf("%f, %f, %f\n", x, y, z);
    textures[t].x = x;
    textures[t].y = y;
    textures[t].z = z;
    t ++;
}

void model::insert_normal(float x, float y, float z){
    //printf("%f, %f, %f\n", x, y, z);
    normals[n].x = x;
    normals[n].y = y;
    normals[n].z = z;
    n ++;
}

//Insert a TRI into the model objects. Handle QUADS in model loader function and split into tris.
void model::insert_face(int vx, int vtx, int vnx, int vy, int vty, int vny, int vz, int vtz, int vnz){
    faces[f].x = vx - 1;
    faces[f].y = vtx - 1;
    faces[f].z = vnx - 1;
    printf("%i: ", int(faces[f].x));
    printf("%f, %f, %f\t\n", verticies[int(faces[f].x)].x, verticies[int(faces[f].x)].y, verticies[int(faces[f].x)].z);
    f++;
    faces[f].x = vy - 1;
    faces[f].y = vty - 1;
    faces[f].z = vny - 1;
    printf("%i: ", int(faces[f].x));
    printf("%f, %f, %f\t\n", verticies[int(faces[f].x)].x, verticies[int(faces[f].x)].y, verticies[int(faces[f].x)].z);
    f++;
    faces[f].x = vz - 1;
    faces[f].y = vtz - 1;
    faces[f].z = vnz - 1;

    printf("%i: ", int(faces[f].x));
    printf("%f, %f, %f\t\n", verticies[int(faces[f].x)].x, verticies[int(faces[f].x)].y, verticies[int(faces[f].x)].z);
    f ++;
}

//Call to draw a model, used in the Display Function
void model::draw(){
    for(int i = 0; i < fcount * 3; i+=3){
        glBegin(GL_TRIANGLES);
            glNormal3f(normals[int(faces[i].z)].x, normals[int(faces[i].z)].y, normals[int(faces[i].z)].z);
            glTexCoord3f(textures[int(faces[i].y)].x, textures[int(faces[i].y)].y, textures[int(faces[i].y)].z);
            glVertex3f(verticies[int(faces[i].x)].x, verticies[int(faces[i].x)].y, verticies[int(faces[i].x)].z);

            glNormal3f(normals[int(faces[i + 1].z)].x, normals[int(faces[i + 1].z)].y, normals[int(faces[i + 1].z)].z);
            glTexCoord3f(textures[int(faces[i + 1].y)].x, textures[int(faces[i + 1].y)].y, textures[int(faces[i + 1].y)].z);
            glVertex3f(verticies[int(faces[i + 1].x)].x, verticies[int(faces[i + 1].x)].y, verticies[int(faces[i + 1].x)].z);

            glNormal3f(normals[int(faces[i + 2].z)].x, normals[int(faces[i + 2].z)].y, normals[int(faces[i + 2].z)].z);
            glTexCoord3f(textures[int(faces[i + 2].y)].x, textures[int(faces[i + 2].y)].y, textures[int(faces[i + 2].y)].z);
            glVertex3f(verticies[int(faces[i + 2].x)].x, verticies[int(faces[i + 2].x)].y, verticies[int(faces[i + 2].x)].z);
        glEnd();
    }
    return;
}

/* GLUT callback Handlers */

//Creates and returns a new model object with arrays of verticies, texture coords, normals and faces read from a .obj file.
model modelLoader(char* filename){
    ifstream myObject;
    string line;
    model newModel;

    myObject.open(filename, ifstream::in);

    //iterate over beginning of file until reaching a line with either 'd' to get counts or 'v'
    do{
        getline(myObject, line);
    }while(line[0] != 'd' && line[0] != 'v');

    stringstream ss(line);
    string type;
    ss >> type;
    if (type == "d"){    //If counts are available in file, use for model
        int vcount, tcount, ncount, fcount;
        ss >> vcount;
        ss >> tcount;
        ss >> ncount;
        if (!(ss >> fcount)){   //If stringstream is bad, there are no texture coordinates. Fix normal and face counts and set texture count to 0.
            fcount = ncount;
            ncount = tcount;
            tcount = 0;
        }


        printf("%i, %i, %i, %i\n", vcount, tcount, ncount, fcount); //Print all count numbers for correctness
        newModel.set_counts(vcount, tcount, ncount, fcount);

    }
    else{               //if counts not in file, create counts
        myObject.clear();
        myObject.seekg(0, ios::beg);
        int vcount, tcount, ncount, fcount;
        vcount = 0;
        tcount = 0;
        ncount = 0;
        fcount = 0;

        while(getline(myObject, line)){
            stringstream ss(line);
            string res;
            ss >> res;


            if (res == "v"){
                vcount += 1;
            }
            else if (res == "vn"){
                ncount += 1;
            }
            else if (res == "f"){
                fcount += 1;
            }
            else if (res == "vt"){
                tcount += 1;
            }
        }

        printf("%i, %i, %i, %i\n", vcount, tcount, ncount, fcount); //Print all count numbers for correctness
        newModel.set_counts(vcount, tcount, ncount, fcount);
    }

    myObject.clear();
    myObject.seekg(0, ios::beg);

    while(getline(myObject, line)){
        stringstream ss(line);
        string res;

        //read first segment containing information type "v" "vn"
        ss >> res;


        if (res == "v"){
            float x, y, z;
            ss >> x;
            ss >> y;
            ss >> z;
            newModel.insert_vertex(x, y, z);
        }
        else if (res == "vn"){
            float x, y, z;
            ss >> x;
            ss >> y;
            ss >> z;

            newModel.insert_normal(x, y, z);
        }
        else if (res == "f"){
            string p1v, p1vt, p1vn, p2v, p2vt, p2vn, p3v, p3vt, p3vn;
            ss >> res;
            stringstream point1(res);
            getline(point1, p1v, '/');
            getline(point1, p1vt, '/');
            getline(point1, p1vn, '/');
            ss >> res;
            stringstream point2(res);
            getline(point2, p2v, '/');
            getline(point2, p2vt, '/');
            getline(point2, p2vn, '/');
            ss >> res;
            stringstream point3(res);
            getline(point3, p3v, '/');
            getline(point3, p3vt, '/');
            getline(point3, p3vn, '/');

            newModel.insert_face(stoi(p1v), stoi(p1vt), stoi(p1vn), stoi(p2v), stoi(p2vt), stoi(p2vn), stoi(p3v), stoi(p3vt), stoi(p3vn));

            //printf("%i, %i, %i\t %i, %i, %i\t %i, %i, %i\n ",stoi(p1v), stoi(p1vt), stoi(p1vn), stoi(p2v), stoi(p2vt), stoi(p2vn), stoi(p3v), stoi(p3vt), stoi(p3vn));
        }
        else if (res == "vt"){
            float x, y;
            ss >> x;
            ss >> y;

            newModel.insert_texture(x, y, 0);
        }

    }

    myObject.close();
    //newModel.print_v();
    return newModel;
}

void textureLoader(char* filename, unsigned int id){
    glEnable(GL_TEXTURE_2D);
    glGenTextures(1, &texID[id]);
    glBindTexture(GL_TEXTURE_2D, texID[id]);

    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);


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


void cubemapLoader(int id){
    glEnable(GL_TEXTURE_CUBE_MAP);
    glGenTextures(1, &texID[id]);
    glBindTexture(GL_TEXTURE_CUBE_MAP, texID[id]);

    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    texID[id] = SOIL_load_OGL_cubemap("images/right.jpg", "images/left.jpg", "images/top.jpg", "images/bottom.jpg", "images/front.jpg", "images/back.jpg", 0, 0, SOIL_LOAD_RGB);

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
}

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

 /**DRAW A SKYBOX WITH CUBEMAP DIRECTION COORDS**/
 static void skybox(float size){
     glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f); // Normal Back Face
        glTexCoord3f(-1.0f, 1.0f, -1.0f); glVertex3f(-size, size, -size); // Top Right Of The Texture and Quad
        glTexCoord3f(-1.0f, -1.0f, -1.0f); glVertex3f(-size, -size, -size); // Bottom Right Of The Texture and Quad
        glTexCoord3f(1.0f, -1.0f, -1.0f); glVertex3f( size, -size, -size); // Bottom Left Of The Texture and Quad
        glTexCoord3f(1.0f, 1.0f, -1.0f); glVertex3f( size, size, -size); // Top Left Of The Texture and Quad
    glNormal3f(-1.0f, 0.0f, 0.0f); // Left Face
        glTexCoord3f(-1.0f, -1.0f, 1.0f); glVertex3f(-size, -size, size); // Bottom Right Of The Texture and Quad
        glTexCoord3f(-1.0f, -1.0f, -1.0f); glVertex3f(-size, -size, -size); // Bottom Left Of The Texture and Quad
        glTexCoord3f(-1.0f, 1.0f, -1.0f); glVertex3f(-size, size, -size); // Top Left Of The Texture and Quad
        glTexCoord3f(-1.0f, 1.0f, 1.0f); glVertex3f(-size, size, size); // Top Right Of The Texture and Quad
    glNormal3f(1.0f, 0.0f, 0.0f); // Right face
        glTexCoord3f(1.0f, -1.0f, -1.0f); glVertex3f( size, -size, -size); // Bottom Right Of The Texture and Quad
        glTexCoord3f(1.0f, -1.0f, 1.0f); glVertex3f( size, -size, size); // Bottom Left Of The Texture and Quad
        glTexCoord3f(1.0f, 1.0f, 1.0f); glVertex3f( size, size, size); // Top Left Of The Texture and Quad
        glTexCoord3f(1.0f, 1.0f, -1.0f); glVertex3f( size, size, -size); // Top Right Of The Texture and Quad
     glNormal3f(0.0f, 0.0f, 1.0f); // Normal Front Face
        glTexCoord3f(-1.0f, -1.0f, 1.0f); glVertex3f(-size, -size, size); // Bottom Left Of The Texture and Quad
        glTexCoord3f(-1.0f, 1.0f, 1.0f); glVertex3f(-size, size, size); // Top Left Of The Texture and Quad
        glTexCoord3f(1.0f, 1.0f, 1.0f); glVertex3f( size, size, size); // Top Right Of The Texture and Quad
        glTexCoord3f(1.0f, -1.0f, 1.0f); glVertex3f( size, -size, size); // Bottom Right Of The Texture and Quad
    glNormal3f(0.0f, 1.0f, 0.0f); // Normals Top Face
        glTexCoord3f(-1.0f, 1.0f, -1.0f); glVertex3f(-size, size, -size); // Top Left Of The Texture and Quad
        glTexCoord3f(1.0f, 1.0f, -1.0f); glVertex3f( size, size, -size); // Top Right Of The Texture and Quad
        glTexCoord3f(1.0f, 1.0f, 1.0f); glVertex3f( size, size, size); // Bottom Right Of The Texture and Quad
        glTexCoord3f(-1.0f, 1.0f, 1.0f); glVertex3f(-size, size, size); // Bottom Left Of The Texture and Quad
    glNormal3f(0.0f, -1.0f, 0.0f); // Bottom Face
        glTexCoord3f(-1.0f, -1.0f, -1.0f); glVertex3f(-size, -size, -size); // Top Right Of The Texture and Quad
        glTexCoord3f(-1.0f,-1.0f, 1.0f); glVertex3f(-size, -size, size); // Bottom Right Of The Texture and Quad
        glTexCoord3f(1.0f, -1.0f, 1.0f); glVertex3f( size, -size, size); // Bottom Left Of The Texture and Quad
        glTexCoord3f(1.0f, -1.0f, -1.0f); glVertex3f( size, -size, -size); // Top Left Of The Texture and Quad
     glEnd();
 }

 /**DRAW A CUBE WITH 2D TEXTURE COORDINATES**/
  static void cube(float size){
     glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f); // Normal Back Face
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-size, size, -size); // Top Right Of The Texture and Quad
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-size, -size, -size); // Bottom Right Of The Texture and Quad
        glTexCoord2f(0.0f, 0.0f); glVertex3f( size, -size, -size); // Bottom Left Of The Texture and Quad
        glTexCoord2f(0.0f, 1.0f); glVertex3f( size, size, -size); // Top Left Of The Texture and Quad
    glNormal3f(-1.0f, 0.0f, 0.0f); // Left Face
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-size, -size, size); // Bottom Right Of The Texture and Quad
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-size, -size, -size); // Bottom Left Of The Texture and Quad
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-size, size, -size); // Top Left Of The Texture and Quad
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-size, size, size); // Top Right Of The Texture and Quad
    glNormal3f(1.0f, 0.0f, 0.0f); // Right face
        glTexCoord2f(1.0f, 0.0f); glVertex3f( size, -size, -size); // Bottom Right Of The Texture and Quad
        glTexCoord2f(0.0f, 0.0f); glVertex3f( size, -size, size); // Bottom Left Of The Texture and Quad
        glTexCoord2f(0.0f, 1.0f); glVertex3f( size, size, size); // Top Left Of The Texture and Quad
        glTexCoord2f(1.0f, 1.0f); glVertex3f( size, size, -size); // Top Right Of The Texture and Quad
     glNormal3f(0.0f, 0.0f, 1.0f); // Normal Front Face
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-size, -size, size); // Bottom Left Of The Texture and Quad
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-size, size, size); // Top Left Of The Texture and Quad
        glTexCoord2f(1.0f, 1.0f); glVertex3f( size, size, size); // Top Right Of The Texture and Quad
        glTexCoord2f(1.0f, 0.0f); glVertex3f( size, -size, size); // Bottom Right Of The Texture and Quad
    glNormal3f(0.0f, 1.0f, 0.0f); // Normals Top Face
        glTexCoord2f(0.0f, 1.0f); glVertex3f(-size, size, -size); // Top Left Of The Texture and Quad
        glTexCoord2f(1.0f, 1.0f); glVertex3f( size, size, -size); // Top Right Of The Texture and Quad
        glTexCoord2f(1.0f, 0.0f); glVertex3f( size, size, size); // Bottom Right Of The Texture and Quad
        glTexCoord2f(0.0f, 0.0f); glVertex3f(-size, size, size); // Bottom Left Of The Texture and Quad
    glNormal3f(0.0f, -1.0f, 0.0f); // Bottom Face
        glTexCoord2f(1.0f, 1.0f); glVertex3f(-size, -size, -size); // Top Right Of The Texture and Quad
        glTexCoord2f(1.0f, 0.0f); glVertex3f(-size, -size, size); // Bottom Right Of The Texture and Quad
        glTexCoord2f(0.0f, 0.0f); glVertex3f( size, -size, size); // Bottom Left Of The Texture and Quad
        glTexCoord2f(0.0f, 1.0f); glVertex3f( size, -size, -size); // Top Left Of The Texture and Quad
     glEnd();
 }

/**DISPLAY**/
static void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    //Skybox
    glRotatef(skybox_rot.x, 1, 0, 0);
    glRotatef(skybox_rot.y, 0, 1, 0);

    glPushMatrix();
        glEnable(GL_TEXTURE_CUBE_MAP);
        glDepthMask(GL_FALSE);
        glBindTexture(GL_TEXTURE_CUBE_MAP, texID[CUBEMAP]);
        skybox(1);
        glDepthMask(GL_TRUE);
        glDisable(GL_TEXTURE_CUBE_MAP);
    glPopMatrix();

    gluLookAt(0, 0, 10, 0.0, 0.0,0.0,0.0, 1.0,0.0);

    if(WireFrame)
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);		//Draw Our Mesh In Wireframe Mesh
	else
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);		//Toggle WIRE FRAME


    // Move Camera
    glTranslatef(camera_pos.x, camera_pos.y, camera_pos.z);

    // Zoom Scene
    glScalef(scene_zoom, scene_zoom, scene_zoom);

    //Cube
    glPushMatrix();
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texID[ROCKWALL]);
        glScalef(2,2,2);
        glRotatef(model_rot.x, 1, 0, 0);
        glRotatef(model_rot.y, 0, 1, 0);
        myEle.draw();

    glPopMatrix();

    glutSwapBuffers();
}

static void key(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 'w':
            model_rot.x = int(model_rot.x - model_rot_speed) % 360;
            break;
        case 'a':
            model_rot.y = int(model_rot.y - model_rot_speed) % 360;
            break;
        case 's':
            model_rot.x = int(model_rot.x + model_rot_speed) % 360;
            break;
        case 'd':
            model_rot.y = int(model_rot.y + model_rot_speed) % 360;
            break;
        case 'i':
            camera_pos.y -= cam_speed;
            break;
        case 'j':
            camera_pos.x += cam_speed;
            break;
        case 'k':
            camera_pos.y += cam_speed;
            break;
        case 'l':
            camera_pos.x -= cam_speed;
            break;
        case 'o':
            camera_pos.x = 0.0f;
            camera_pos.y = 0.0f;
            camera_pos.z = 0.0f;
        case 'z':
            scene_zoom *= zoom_amount;
            break;
        case 'x':
            scene_zoom /= zoom_amount;
            break;
        case ' ':
            //RESET ALL
            model_rot.x = 0.0f;
            model_rot.y = 0.0f;
            skybox_rot.x = 0.0f;
            skybox_rot.y = 0.0f;

            camera_pos.x  = 0.0f;
            camera_pos.y = 0.0f;

            scene_zoom = 1.0;
            break;
        case 27 :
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
        skybox_rot.x = int(skybox_rot.x - skybox_rot_speed) % 360;
        break;
    case GLUT_KEY_LEFT:
        skybox_rot.y = int(skybox_rot.y - skybox_rot_speed) % 360;
        break;
    case GLUT_KEY_DOWN:
        skybox_rot.x = int(skybox_rot.x + skybox_rot_speed) % 360;
        break;
    case GLUT_KEY_RIGHT:
        skybox_rot.y = int(skybox_rot.y + skybox_rot_speed) % 360;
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

    //glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    //glEnable(GL_LIGHTING);

    textureLoader("images/rockwall.jpg", ROCKWALL);
    cubemapLoader(CUBEMAP);

    //Model Loading

    //myCow = modelLoader("objects/cow.obj");
    //myCube = modelLoader("objects/cube.obj");
    myEle = modelLoader("objects/cube.obj");

    //printf("%i", CUBEMAP);

}


/* Program entry point */

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);

    glutInitWindowSize(800,600);
    glutInitWindowPosition(10,10);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    glutCreateWindow("Model Loader");
    init();
    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(key);
    glutSpecialFunc(Specialkeys);

    glutIdleFunc(idle);
    glutMainLoop();

    return EXIT_SUCCESS;
}
