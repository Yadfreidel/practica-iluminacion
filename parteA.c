/*
 * PARTE A - Ubica cada elemento (20%)
 * Computación Gráfica I (ISW-411) - UCE Recinto Punta Cana
 * Compilar: gcc parteA.c -o parteA -lglut -lGL -lGLU -lm
 *
 * Las 10 líneas sueltas ya están ordenadas y numeradas según el orden
 * en que aparecen. Cada una lleva un comentario de QUÉ hace y POR QUÉ va ahí.
 */
#include <GL/glut.h>

/* ================= initLuz(): se ejecuta UNA SOLA VEZ ================= */
/* Aquí va la CONFIGURACIÓN: son "interruptores" y datos de la luz que
 * quedan guardados en el estado de OpenGL y no cambian entre frames.   */
void initLuz() {
    GLfloat posLuz[] = {4, 6, 5, 1};          /* w=1 -> luz posicional   */
    GLfloat difusa[] = {0.9, 0.9, 0.9, 1};    /* color de la luz         */

    glEnable(GL_DEPTH_TEST);      /* (7) activa el z-buffer: lo cercano tapa a lo lejano */
    glEnable(GL_LIGHTING);        /* (2) enciende el MOTOR de iluminación (interruptor general) */
    glEnable(GL_LIGHT0);          /* (5) enciende la lámpara nº 0 (el motor solo no basta) */
    glLightfv(GL_LIGHT0, GL_POSITION, posLuz); /* (4) dónde está la luz */
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);  /* (9) de qué color es la luz difusa */
    glEnable(GL_COLOR_MATERIAL);  /* (10) hace que glColor3f defina el material */
}

/* ================= display(): se ejecuta CADA FRAME ================= */
/* Aquí va lo que cambia o se redibuja en cada cuadro.                  */
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); /* (3) borra color y profundidad del frame anterior */
    glLoadIdentity();                                   /* reinicia la matriz de modelview */
    gluLookAt(0, 2, 7,  0, 0, 0,  0, 1, 0);             /* (8) coloca la cámara */
    glColor3f(0.8, 0.3, 0.2);                           /* (6) color/material del objeto (se usa por COLOR_MATERIAL) */
    glutSolidSphere(1.0, 30, 30);                       /* (1) dibuja la esfera (ya trae normales) */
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
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(640, 480);
    glutCreateWindow("Parte A - Ubica cada elemento");
    initLuz();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();
    return 0;
}

/* =====================================================================
 *                    RESPUESTAS A LAS 4 PREGUNTAS
 * =====================================================================
 *
 * 1) ¿Qué va en initLuz() y qué en display()?
 *    initLuz() (una vez):  glEnable(GL_DEPTH_TEST), glEnable(GL_LIGHTING),
 *       glEnable(GL_LIGHT0), glLightfv(... POSITION), glLightfv(... DIFFUSE),
 *       glEnable(GL_COLOR_MATERIAL).
 *       Son configuración: activan características y fijan los datos de la
 *       luz. Se guardan en el estado de OpenGL, así que repetirlas cada frame
 *       sería trabajo inútil.
 *    display() (cada frame): glClear, gluLookAt, glColor3f, glutSolidSphere.
 *       glClear porque hay que borrar el frame anterior; gluLookAt porque la
 *       matriz se reinicia con glLoadIdentity en cada frame; glColor3f y
 *       glutSolidSphere porque son el DIBUJO, que se rehace en cada cuadro.
 *
 * 2) ¿Por qué glEnable(GL_LIGHTING) debe ir ANTES de dibujar?
 *    Porque OpenGL calcula la iluminación en el momento en que procesa cada
 *    vértice. Si el objeto se dibuja con GL_LIGHTING apagado, sus vértices
 *    salen con el color plano de glColor (sin sombra ni volumen) y
 *    activar la luz después no los corrige: lo ya dibujado no se recalcula.
 *
 * 3) ¿Qué pasa si quito glEnable(GL_DEPTH_TEST)?
 *    No hay z-buffer, así que OpenGL pinta en el orden en que se dibuja, sin
 *    comparar profundidades. Lo que se dibuja después tapa a lo anterior aunque
 *    esté más lejos: en la esfera se verían caras traseras sobre las
 *    delanteras y el objeto se vería "al revés" o con huecos raros.
 *
 * 4) ¿Qué componente de la luz controla el punto de brillo (el reflejo)?
 *    La componente ESPECULAR: glLightfv(GL_LIGHT0, GL_SPECULAR, ...).
 *    (Además el material necesita GL_SPECULAR y GL_SHININESS; por eso en este
 *    programa de la Parte A, que solo tiene luz difusa, NO aparece brillo.)
 */
