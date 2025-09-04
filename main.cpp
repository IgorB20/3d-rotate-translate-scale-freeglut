#define GL_SILENCE_DEPRECATION
#include <GL/freeglut.h>


float rot_ele_x;
float rot_ele_y;
float rot_ele_z;
float translate_x = 0;
float translate_y = 0;
float scale = 1;
int xaxis = 0;
int yaxis = 0;
int zaxis = 0;

void keyboard(unsigned char key, int x, int y);
void specialKeys(int key, int x, int y);

void initGL() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); //Coloca a cor de background para preto e opaco
    glClearDepth(1.0f);                   // Define o buffer de profundidade para o mais distante possível
    glEnable(GL_DEPTH_TEST);   // Habilita o culling de profundidade
    glDepthFunc(GL_LEQUAL);    // Define o tipo de teste de profundidade
}

void timer(int value) {
    glutPostRedisplay();
    glutTimerFunc(10, timer, 0);
}



void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Limpa o buffer de cor e o de profundidade
    glMatrixMode(GL_MODELVIEW);     //Operar na matriz de ModelView

    glLoadIdentity();                 // Reseta para a matriz identidade
    
    glTranslatef(translate_x, translate_y, -10.0f);
    glRotatef(rot_ele_x, 1, 0, 0);
    glRotatef(rot_ele_y, 0, 1, 0);
    glRotatef(rot_ele_z, 0, 0, 1);
    glScalef(scale, scale, scale);
    //glRotatef(30, 0, 0, 1); // gira 30° em torno do eixo Z
    glBegin(GL_QUADS);                // Começa a desenhar o cubo
       // Face de cima (y = 1.0f)
       // Define os vértice em ordem anti-horário com a face apontando para cima
    glColor3f(0.0f, 1.0f, 0.0f);     // Verde
    glVertex3f(1.0f, 1.0f, -1.0f);
    glVertex3f(-1.0f, 1.0f, -1.0f);
    glVertex3f(-1.0f, 1.0f, 1.0f);
    glVertex3f(1.0f, 1.0f, 1.0f);

    // Face de cima (y = -1.0f)
    glColor3f(1.0f, 0.5f, 0.0f);     // Laranja
    glVertex3f(1.0f, -1.0f, 1.0f);
    glVertex3f(-1.0f, -1.0f, 1.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f(1.0f, -1.0f, -1.0f);

    // Face da frente  (z = 1.0f)
    glColor3f(1.0f, 0.0f, 0.0f);     // Vermelho
    glVertex3f(1.0f, 1.0f, 1.0f);
    glVertex3f(-1.0f, 1.0f, 1.0f);
    glVertex3f(-1.0f, -1.0f, 1.0f);
    glVertex3f(1.0f, -1.0f, 1.0f);

    // Face de trás (z = -1.0f)
    glColor3f(1.0f, 1.0f, 0.0f);     // Amarelo
    glVertex3f(1.0f, -1.0f, -1.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f(-1.0f, 1.0f, -1.0f);
    glVertex3f(1.0f, 1.0f, -1.0f);

    // Face esquerda (x = -1.0f)
    glColor3f(0.0f, 0.0f, 1.0f);     // Azul
    glVertex3f(-1.0f, 1.0f, 1.0f);
    glVertex3f(-1.0f, 1.0f, -1.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f(-1.0f, -1.0f, 1.0f);

    // Face direita (x = 1.0f)
    glColor3f(1.0f, 0.0f, 1.0f);     // Magenta
    glVertex3f(1.0f, 1.0f, -1.0f);
    glVertex3f(1.0f, 1.0f, 1.0f);
    glVertex3f(1.0f, -1.0f, 1.0f);
    glVertex3f(1.0f, -1.0f, -1.0f);
    glEnd();

    glutSwapBuffers();  // Double Buffer, troca o atual pelo que está aguardando
}


//Função de redesenhou prioriza o aspecto da projeção
void reshape(GLsizei width, GLsizei height) {
    if (height == 0) height = 1;
    GLfloat aspect = (GLfloat)width / (GLfloat)height;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, aspect, 0.1f, 100.0f);
}


int main(int argc, char** argv) {
    glutInit(&argc, argv);

   // glutInitDisplayMode(GLUT_DOUBLE); // Double buffer
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(640, 480);
    glutInitWindowPosition(50, 50);

    glutCreateWindow("3D Shapes");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(10, timer, 0);
    initGL();
    glutMainLoop();
    return 0;
}


void keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case 27:
        exit(0);
        break;
            
    case 'd':
        rot_ele_y = rot_ele_y + 4;
        if (rot_ele_y > 360) rot_ele_y = rot_ele_y - 360;
        break;
        
    case 'a':
        rot_ele_y = rot_ele_y - 4;
        if (rot_ele_y < 360) rot_ele_y = rot_ele_y + 360;
        break;
            
    case 'w':
        rot_ele_x = rot_ele_x - 4;
        if (rot_ele_x < 360) rot_ele_x = rot_ele_x + 360;
        break;
            
    case 's':
        rot_ele_x = rot_ele_x + 4;
        if (rot_ele_x > 360) rot_ele_x = rot_ele_x - 360;
        break;
            
    case 'e':
        rot_ele_z = rot_ele_z - 4;
        if (rot_ele_z < 360) rot_ele_z = rot_ele_z + 360;
        break;
            
    case 'q':
        rot_ele_z = rot_ele_z + 4;
        if (rot_ele_z > 360) rot_ele_z = rot_ele_z - 360;
        break;
            
    case 'i':
        scale = scale + 0.2;
        break;
            
    case 'o':
        scale = scale - 0.2;
        break;
    
    }
}

void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:    translate_y += 0.1; break;
        case GLUT_KEY_DOWN:  translate_y -= 0.1; break;
        case GLUT_KEY_LEFT:  translate_x -= 0.1; break;
        case GLUT_KEY_RIGHT: translate_x += 0.1; break;
    }
}

