#include "solarsystemglwidget.h"
#include "celestialbody.h"
#include <QDateTime>
#include <QGuiApplication>
#include <QPainter>
#include <QDebug>
#include <cmath>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QTimer>
#include <QVector3D>
#include <QMatrix4x4>
#include <QVector4D>
#include <GL/gl.h>

const double PI = std::acos(-1.0); 
const double TIME_STEP_DAYS = 5.0;
const double AU_TO_LOG_SCALE = 50.0;
const double RADIUS_SCALE = 200000.0;

// Static Planet Data
PlanetData SUN_DATA =       {"Sun", QColor(255, 150, 0), 695700.0, 0.0, 0.0, 1.0, 0.0, true};
PlanetData MERCURY_DATA =   {"Mercury", QColor(190, 190, 190), 2439.7, 0.387, 0.205, 87.97, 0.0, false};
PlanetData VENUS_DATA =     {"Venus", QColor(255, 170, 0), 6051.8, 0.723, 0.007, 224.7, 1.57, false};
PlanetData EARTH_DATA =     {"Earth", QColor(0, 100, 200), 6371.0, 1.000, 0.017, 365.25, 3.14, false};
PlanetData MARS_DATA =      {"Mars", QColor(200, 50, 0), 3389.5, 1.524, 0.093, 686.98, 4.71, false};
PlanetData JUPITER_DATA =   {"Jupiter", QColor(210, 180, 140), 69911.0, 5.204, 0.048, 4332.6, 0.5, false};
PlanetData SATURN_DATA =    {"Saturn", QColor(230, 210, 180), 58232.0, 9.582, 0.056, 10759.2, 5.0, false};
PlanetData URANUS_DATA =    {"Uranus", QColor(173, 216, 230), 25362.0, 19.201, 0.047, 30688.5, 3.8, false};
PlanetData NEPTUNE_DATA =   {"Neptune", QColor(0, 0, 139), 24622.0, 30.047, 0.009, 60182.0, 1.0, false};


// ===============================================
// CONSTRUCTOR AND DESTRUCTOR
// ===============================================

SolarSystemGLWidget::SolarSystemGLWidget(QWidget *parent)
    : QOpenGLWidget(parent) 
{
    setWindowTitle("Solar System Tracker 🪐");
    setMouseTracking(true);

    PlanetData* dataArray[] = {
        &SUN_DATA, &MERCURY_DATA, &VENUS_DATA, &EARTH_DATA, &MARS_DATA,
        &JUPITER_DATA, &SATURN_DATA, &URANUS_DATA, &NEPTUNE_DATA
    };

    for (PlanetData* data : dataArray) {
        PlanetData* dataCopy = new PlanetData(*data); 
        allPlanetData.append(dataCopy);
        bodies.append(new CelestialBody(dataCopy));
    }

    animationTimer = new QTimer(this);
    connect(animationTimer, &QTimer::timeout, this, &SolarSystemGLWidget::updateAnimation);
    animationTimer->start(20);
}

SolarSystemGLWidget::~SolarSystemGLWidget() 
{
    for (CelestialBody* body : bodies) {
        delete body;
    }
    for (PlanetData* data : allPlanetData) {
        delete data;
    }
}

// ===============================================
// SLOTS
// ===============================================

void SolarSystemGLWidget::updateAnimation() {
    for (CelestialBody* body : bodies) {
        body->updatePosition(TIME_STEP_DAYS); 
    }
    update();
}

// ===============================================
// 3D FUNCTIONALITY
// ===============================================

void SolarSystemGLWidget::initializeGL() {
    initializeOpenGLFunctions(); 
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    
    GLfloat light_position[] = { 0.0, 0.0, 0.0, 1.0 }; 
    GLfloat ambient_light[] = { 0.1f, 0.1f, 0.1f, 1.0f };
    GLfloat diffuse_light[] = { 1.0f, 1.0f, 0.8f, 1.0f };
    
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient_light);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse_light);
    glEnable(GL_LIGHT0);
}

void SolarSystemGLWidget::resizeGL(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    float aspect = (float)w / (float)h;
    float zNear = 0.1f;
    float zFar = 1000.0f;
    float fovY = 60.0f;
    
    float f = 1.0f / tanf((fovY / 2.0f) * PI / 180.0f);
    
    GLfloat projectionMatrix[16] = {
        f / aspect, 0, 0, 0,
        0, f, 0, 0,
        0, 0, (zFar + zNear) / (zNear - zFar), -1,
        0, 0, (2 * zFar * zNear) / (zNear - zFar), 0
    };
    
    glLoadMatrixf(projectionMatrix);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void SolarSystemGLWidget::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Camera Positioning (LookAt equivalent)
    glTranslatef(0.0f, 0.0f, -100.0f); 

    // Rotation of the Scene
    glRotatef(rotationX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotationY, 0.0f, 1.0f, 0.0f);

    // Zoom
    glScalef(zoomLevel, zoomLevel, zoomLevel);

    drawStars(500, 500.0f);
    
    QPainter painter(this);
    
    for (CelestialBody* body : bodies) {
        
        float distance = (float)std::log10(body->getSemiMajorAxis() * 10 + 1.0) * AU_TO_LOG_SCALE; 
        float angle = (float)body->getCurrentAngle();
        
        float x = distance * std::cos(angle);
        float y = distance * std::sin(angle);
        float z = 0.0f; 
        
        float visualRadius = body->getRadiusKm() / (float)RADIUS_SCALE;
        
        glPushMatrix(); 
        glTranslatef(x, y, z); 

        drawSphere(visualRadius, 32, body->getColor(), body->isSun()); 
        
        glPopMatrix(); 
        
        // --- 2D LABELS ---
        QPoint screenPos;
        // Project 3D coordinate to 2D screen
        if (projectToScreen(x, y, z, &screenPos)) {
            drawTextOverlay(&painter, screenPos, body->getName());
        }
    }
}

// ===============================================
// 3D GRAPHICS AND HELPER FUNCTIONS
// ===============================================

void SolarSystemGLWidget::drawTextOverlay(QPainter *painter, const QPoint& screenPos, const QString& text) {
    painter->setPen(Qt::white);
    painter->setFont(QFont("Arial", 10, QFont::Bold));
    // Center the text horizontally above the planet
    QFontMetrics fm(painter->font());
    int textWidth = fm.horizontal advance(text);
    painter->drawText(screenPos.x() - textWidth / 2, screenPos.y() - 15, text);
}

bool SolarSystemGLWidget::projectToScreen(float x, float y, float z, QPoint *screenPos) {
    GLdouble modelview[16];
    GLdouble projection[16];
    GLint viewport[4];
    
    glGetDoublev(GL_MODELVIEW_MATRIX, modelview);
    glGetDoublev(GL_PROJECTION_MATRIX, projection);
    glGetIntegerv(GL_VIEWPORT, viewport);
    
    float modelviewFloat[16], projectionFloat[16];
    for (int i = 0; i < 16; ++i) {
        modelviewFloat[i] = (float)modelview[i];
        projectionFloat[i] = (float)projection[i];
    }

    QMatrix4x4 modelMatrix(modelviewFloat);
    QMatrix4x4 projMatrix(projectionFloat);
    
    QVector4D pointIn3D(x, y, z, 1.0f);
    QVector4D pointInClip = projMatrix * modelMatrix * pointIn3D;

    if (pointInClip.w() == 0.0f || pointInClip.z() < -1.0f || pointInClip.z() > 1.0f) {
        return false;
    }

    QVector3D pointInNdc = pointInClip.toVector3D() / pointInClip.w();

    screenPos->setX((int)(viewport[0] + viewport[2] * (pointInNdc.x() + 1.0) / 2.0));
    screenPos->setY((int)(viewport[1] + viewport[3] * (1.0 - (pointInNdc.y() + 1.0) / 2.0)));

    return true;
}


void SolarSystemGLWidget::drawSphere(float radius, int slices, const QColor& color, bool isSun) {
    glColor3f(color.redF(), color.greenF(), color.blueF());
    
    if (isSun) {
        GLfloat light_emission[] = { 1.0f, 0.8f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT, GL_EMISSION, light_emission);
    } else {
        GLfloat mat_ambient[] = { color.redF() * 0.5f, color.greenF() * 0.5f, color.blueF() * 0.5f, 1.0f };
        GLfloat mat_diffuse[] = { color.redF(), color.greenF(), color.blueF(), 1.0f };
        glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
        GLfloat zero_emission[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT, GL_EMISSION, zero_emission);
    }
    
    // Draw Sphere (uses GL_TRIANGLE_FAN for filled shape)
    // The "ray" issue is fixed by ensuring proper depth handling and
    // by using GL_TRIANGLE_FAN correctly oriented.
    glBegin(GL_TRIANGLE_FAN);
        // Center vertex
        glVertex3f(0.0f, 0.0f, 0.0f);
        for (int i = 0; i <= slices; i++) {
            float theta = i * 2.0f * PI / slices;
            glVertex3f(radius * std::cos(theta), radius * std::sin(theta), 0.0f);
        }
    glEnd();
}

void SolarSystemGLWidget::drawStars(int count, float maxDistance) {
    glColor3f(1.0f, 1.0f, 1.0f); 
    glPointSize(1.0f); 
    glDisable(GL_LIGHTING);
    glBegin(GL_POINTS); 
    
    unsigned int seed = QDateTime::currentMSecsSinceEpoch();
    for (int i = 0; i < count; ++i) {
        float x = (float)(((seed * 1103515245 + 12345) >> 16) & 0x7FFF) / 0x7FFF;
        float y = (float)(((seed * 1103515245 + 12347) >> 16) & 0x7FFF) / 0x7FFF;
        float z = (float)(((seed * 1103515245 + 12349) >> 16) & 0x7FFF) / 0x7FFF;
        
        x = (x - 0.5f) * maxDistance;
        y = (y - 0.5f) * maxDistance;
        z = (z - 0.5f) * maxDistance;

        glVertex3f(x, y, z);
        seed = (seed * 1103515245 + 12345); 
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

// ===============================================
// CAMERA INTERACTION HANDLERS
// ===============================================

void SolarSystemGLWidget::wheelEvent(QWheelEvent *event) {
    if (QGuiApplication::queryKeyboardModifiers().testFlag(Qt::ControlModifier)) {
        double numDegrees = event->angleDelta().y() / 120.0;
        double factor = std::pow(1.1, numDegrees);

        zoomLevel *= (float)factor;
        
        if (zoomLevel < 0.1f) zoomLevel = 0.1f;
        if (zoomLevel > 10.0f) zoomLevel = 10.0f;

        update(); 
    } else {
        QWidget::wheelEvent(event);
    }
}

void SolarSystemGLWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        lastMousePos = event->pos();
    }
}

void SolarSystemGLWidget::mouseMoveEvent(QMouseEvent *event) {
    if (event->buttons() & Qt::LeftButton) {
        
        int dx = event->pos().x() - lastMousePos.x();
        int dy = event->pos().y() - lastMousePos.y();
        
        rotationY += dx * 0.5f; 
        rotationX += dy * 0.5f; 

        if (rotationX > 90.0f) rotationX = 90.0f;
        if (rotationX < -90.0f) rotationX = -90.0f;

        lastMousePos = event->pos();
        update(); 
    }
}

void SolarSystemGLWidget::mouseReleaseEvent(QMouseEvent *event) {
    Q_UNUSED(event);
}
