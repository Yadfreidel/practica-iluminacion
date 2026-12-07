/*
 * PARTE B - Completa la configuración de la luz (35%)
 * Computación Gráfica I (ISW-411) - UCE Recinto Punta Cana
 * Compilar: gcc parteB.c -o parteB -lglut -lGL -lGLU -lm
 */
#include <GL/glut.h>

void initLuz() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);            /* (a) enciende la fuente de luz nº 0 */
    glEnable(GL_DEPTH_TEST);        /* (b) z-buffer: necesario en 3D */

    GLfloat posLuz[]    = {4, 6, 5, 1};
    GLfloat difusa[]    = {0.9, 0.9, 0.9, 1};
    GLfloat ambiente[]  = {0.2, 0.2, 0.2, 1};
    GLfloat especular[] = {1, 1, 1, 1};

    glLightfv(GL_LIGHT0, GL_POSITION, posLuz);     /* (c) POSICIÓN (w=1: posicional) */
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  difusa);     /* (d) color DIFUSO  -> el lado iluminado */
    glLightfv(GL_LIGHT0, GL_AMBIENT,  ambiente);   /* (e) AMBIENTE      -> evita que la sombra sea negra */
    glLightfv(GL_LIGHT0, GL_SPECULAR, especular);  /* (f) ESPECULAR     -> punto de brillo */

    glEnable(GL_COLOR_MATERIAL);                        /* (g) glColor3f define el material... */
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);  /*     ...en ambiente y difuso */

    /* EXTRA necesario para que el brillo SE VEA: el material por defecto
     * tiene especular = (0,0,0), así que sin esto la luz especular no
     * produce nada. GL_SHININESS controla qué tan pequeño/duro es el punto. */
    GLfloat matEsp[] = {1, 1, 1, 1};
    glMaterialfv(GL_FRONT, GL_SPECULAR, matEsp);
    glMaterialf(GL_FRONT, GL_SHININESS, 60.0);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(0, 1, 7, 0, 0, 0, 0, 1, 0);

    glColor3f(0.8, 0.3, 0.2);
    glutSolidSphere(1.3, 40, 40);

    glColor3f(0.2, 0.5, 0.8);
    glPushMatrix();
    glTranslatef(3, 0, 0);
    glutSolidCube(1.3);
    glPopMatrix();

    glutSwapBuffers();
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
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);  /* GLUT_DEPTH: pide el z-buffer */
    glutInitWindowSize(800, 500);
    glutCreateWindow("Parte B - Iluminacion");
    glClearColor(0.05, 0.05, 0.08, 1);
    initLuz();                     /* se llama UNA vez, después de crear la ventana */
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}
