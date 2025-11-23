#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFileDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_actionCameraReset_triggered();

    void on_actionCameraDown_triggered();

    void on_actionCameraUp_triggered();

    void on_actionCameraBack_triggered();

    void on_actionCameraLeft_triggered();

    void on_actionCameraRight_triggered();

    void on_actionCameraForward_triggered();

    void on_actionOpenFile_triggered();

    void on_actionModelSpin_triggered();

    void on_actionModelSwing_triggered();

    void on_actionModelJumpAndRotate_triggered();

    void on_actionModelHover_triggered();

    void on_actionModelNone_triggered();

    void on_comboBoxViewMode_currentIndexChanged(int index);

    void on_pushButtonViewModeReset_clicked();

    void on_radioButtonPersMode_clicked();

    void on_radioButtonOrthoMode_clicked();

    void on_horizontalSliderVerticalAngle_valueChanged(int value);

    void on_spinBoxVerticalAngle_valueChanged(int arg1);

    void on_comboBoxModelAnimation_currentIndexChanged(int index);

    void on_pushButtonModelAnimationController_clicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
