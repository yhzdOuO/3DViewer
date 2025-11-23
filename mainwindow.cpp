#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //setWindowIcon(QIcon(":/icon/icon/cubic-48.png"));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionCameraReset_triggered()
{
    ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::Reset);
}


void MainWindow::on_actionCameraDown_triggered()
{
    ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::PerspectiveDown);
}


void MainWindow::on_actionCameraUp_triggered()
{
    ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::PerspectiveUp);
}


void MainWindow::on_actionCameraBack_triggered()
{
    ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::PerspectiveBack);
}


void MainWindow::on_actionCameraLeft_triggered()
{
    ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::PerspectiveLeft);
}


void MainWindow::on_actionCameraRight_triggered()
{
    ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::PerspectiveRight);
}


void MainWindow::on_actionCameraForward_triggered()
{
    ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::PerspectiveForward);
}


void MainWindow::on_actionOpenFile_triggered()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("open a file."),
        "C:/",
        tr("model(*.obj *ply);;All files(*.*)"));
    qDebug() << ui->openGLWidget->loadObject(fileName);
}


void MainWindow::on_actionModelSpin_triggered()
{
    ui->openGLWidget->getSceneObject().setAnimation(ModelAnimator::Spin);
}


void MainWindow::on_actionModelSwing_triggered()
{
    ui->openGLWidget->getSceneObject().setAnimation(ModelAnimator::Swing);
}


void MainWindow::on_actionModelJumpAndRotate_triggered()
{
    ui->openGLWidget->getSceneObject().setAnimation(ModelAnimator::JumpAndRotate);
}


void MainWindow::on_actionModelHover_triggered()
{
    ui->openGLWidget->getSceneObject().setAnimation(ModelAnimator::Hover);
}


void MainWindow::on_actionModelNone_triggered()
{
    ui->openGLWidget->getSceneObject().setAnimation(ModelAnimator::None);
}

