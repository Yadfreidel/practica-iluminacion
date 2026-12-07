/*
 * PARTE C - Las normales, a mano (45%)
 * Computación Gráfica I (ISW-411) - UCE Recinto Punta Cana
 * Compilar: gcc parteC.c -o parteC -lglut -lGL -lGLU -lm
 */
#include <GL/glut.h>

float angulo = 0.0f;

/* initLuz() reutilizada de la Parte B */
void initLuz() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);   /* por seguridad: re-normaliza las normales */

    GLfloat posLuz[]    = {4, 6, 5, 1};
    GLfloat difusa[]    = {0.9, 0.9, 0.9, 1};
    GLfloat ambiente[]  = {0.2, 0.2, 0.2, 1};
    GLfloat especular[] = {1, 1, 1, 1};
    glLightfv(GL_LIGHT0, GL_POSITION, posLuz);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  difusa);
    glLightfv(GL_LIGHT0, GL_AMBIENT,  ambiente);
    glLightfv(GL_LIGHT0, GL_SPECULAR, especular);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    GLfloat matEsp[] = {0.25, 0.25, 0.25, 1};
    glMaterialfv(GL_FRONT, GL_SPECULAR, matEsp);
    glMaterialf(GL_FRONT, GL_SHININESS, 25.0);
}

void piramide() {
    /*
     * CÓMO ELEGÍ LA NORMAL DE LA CARA FRONTAL:
     * La cara frontal es el triángulo (0,1,0), (-1,-1,1), (1,-1,1). Es la
     * cara que "mira" hacia +Z (hacia el observador), y se inclina hacia
     * arriba porque converge a la punta. La normal es el vector
     * perpendicular a la cara y apuntando hacia AFUERA.
     * Con el eje esencial sería (0,0,1). Calculándola exacta con el
     * producto cruz de dos aristas:
     *    a = v1 - v0 = (-1,-2, 1)
     *    b = v2 - v0 = ( 1,-2, 1)
     *    a x b = (0, 2, 4)  ->  normalizada (0, 0.447, 0.894)
     * Por eso uso (0, 0.447, 0.894): es el eje +Z con una leve inclinación
     * hacia arriba (+Y), como pedía la pista. Las otras 3 caras son la
     * misma idea girada 90 grados cada vez.
     * (El orden de vértices es antihorario visto desde afuera, por eso el
     * producto cruz sale hacia afuera.)
     */
    glBegin(GL_TRIANGLES);
        /* --- CARA FRONTAL (mira hacia +Z) --- */
        glNormal3f(0.0f, 0.447f, 0.894f);
        glVertex3f(0, 1, 0);  glVertex3f(-1, -1, 1);  glVertex3f(1, -1, 1);

        /* --- CARA DERECHA (mira hacia +X) --- */
        glNormal3f(0.894f, 0.447f, 0.0f);
        glVertex3f(0, 1, 0);  glVertex3f(1, -1, 1);   glVertex3f(1, -1, -1);

        /* --- CARA TRASERA (mira hacia -Z) --- */
        glNormal3f(0.0f, 0.447f, -0.894f);
        glVertex3f(0, 1, 0);  glVertex3f(1, -1, -1);  glVertex3f(-1, -1, -1);

        /* --- CARA IZQUIERDA (mira hacia -X) --- */
        glNormal3f(-0.894f, 0.447f, 0.0f);
        glVertex3f(0, 1, 0);  glVertex3f(-1, -1, -1); glVertex3f(-1, -1, 1);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(0, 1.5, 6, 0, 0, 0, 0, 1, 0);

    glColor3f(0.85, 0.45, 0.1);
    glPushMatrix();
    glRotatef(angulo, 0, 1, 0);   /* gira la pirámide; la luz queda quieta */
    piramide();
    glPopMatrix();

    glutSwapBuffers();
}

void timer(int v) {
    angulo += 1.0f;
    if (angulo >= 360.0f) angulo -= 360.0f;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);   /* ~60 fps, vuelve a programarse */
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(640, 480);
    glutCreateWindow("Parte C - Normales a mano");
    glClearColor(0.05, 0.05, 0.08, 1);
    initLuz();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(16, timer, 0);
    glutMainLoop();
    return 0;
}
