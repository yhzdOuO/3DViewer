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
    ui->openGLWidget->getSceneObject().animator().setAnimation(ObjectAnimator::Spin);
}


void MainWindow::on_actionModelSwing_triggered()
{
    ui->openGLWidget->getSceneObject().animator().setAnimation(ObjectAnimator::Swing);
}


void MainWindow::on_actionModelJumpAndRotate_triggered()
{
    ui->openGLWidget->getSceneObject().animator().setAnimation(ObjectAnimator::JumpAndRotate);
}


void MainWindow::on_actionModelHover_triggered()
{
    ui->openGLWidget->getSceneObject().animator().setAnimation(ObjectAnimator::Hover);
}


void MainWindow::on_actionModelNone_triggered()
{
    ui->openGLWidget->getSceneObject().animator().setAnimation(ObjectAnimator::None);
}


void MainWindow::on_comboBoxViewMode_currentIndexChanged(int index)
{
    switch(index) {
    case 1:
        ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::PerspectiveForward);
        break;

    case 2:
        ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::PerspectiveBack);
        break;

    case 3:
        ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::PerspectiveUp);
        break;

    case 4:
        ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::PerspectiveDown);
        break;

    case 5:
        ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::PerspectiveLeft);
        break;

    case 6:
        ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::PerspectiveRight);
        break;

    case 0:
    default:
        ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::Reset);
        break;
    }
}


void MainWindow::on_pushButtonViewModeReset_clicked()
{
    ui->openGLWidget->getCameraViewer().setAnimation(CameraAnimator::AnimationType::Reset);
    ui->comboBoxViewMode->setCurrentIndex(0);
}


void MainWindow::on_radioButtonPersMode_clicked()
{
    ui->openGLWidget->getCameraViewer().setProjectionMode(CameraProjection::ProjectionMode::Perspective);
}


void MainWindow::on_radioButtonOrthoMode_clicked()
{
    ui->openGLWidget->getCameraViewer().setProjectionMode(CameraProjection::ProjectionMode::Orthogonal);
}


void MainWindow::on_horizontalSliderVerticalAngle_valueChanged(int value)
{
    ui->openGLWidget->getCameraViewer().setVerticalAngle(value);
    ui->spinBoxVerticalAngle->setValue(value);
}


void MainWindow::on_spinBoxVerticalAngle_valueChanged(int arg1)
{
    ui->openGLWidget->getCameraViewer().setVerticalAngle(arg1);
    ui->horizontalSliderVerticalAngle->setValue(arg1);
}


void MainWindow::on_comboBoxModelAnimation_currentIndexChanged(int index)
{
    switch(index) {
    case 1:
        ui->openGLWidget->getSceneObject().animator().setAnimation(ObjectAnimator::Spin);
        break;

    case 2:
        ui->openGLWidget->getSceneObject().animator().setAnimation(ObjectAnimator::Swing);
        break;

    case 3:
        ui->openGLWidget->getSceneObject().animator().setAnimation(ObjectAnimator::JumpAndRotate);
        break;

    case 4:
        ui->openGLWidget->getSceneObject().animator().setAnimation(ObjectAnimator::Hover);
        break;

    case 0:
    default:
        ui->openGLWidget->getSceneObject().animator().setAnimation(ObjectAnimator::None);
        break;
    }
}


void MainWindow::on_pushButtonModelAnimationController_clicked()
{
    bool isRunning = ui->openGLWidget->getSceneObject().animator().pause();
    if (isRunning) {
        ui->pushButtonModelAnimationController->setText(QString("暂停"));
    } else {
        ui->pushButtonModelAnimationController->setText(QString("播放"));
    }
}

