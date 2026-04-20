#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QGroupBox>
#include <opencv2/opencv.hpp>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void loadImage();
    void applyGaussianFilters();
    void compareResults();
    void saveImages();

private:
    void setupUI();
    QImage cvMatToQImage(const cv::Mat& mat);
    void displayImage(QLabel* label, const cv::Mat& image);
    void clearAllImages();

    QLabel* m_originalLabel;
    QLabel* m_2DFilterLabel;
    QLabel* m_separableFilterLabel;
    QLabel* m_differenceLabel;

    QLabel* m_2DTimeLabel;
    QLabel* m_separableTimeLabel;

    QPushButton* m_loadButton;
    QPushButton* m_filterButton;
    QPushButton* m_compareButton;
    QPushButton* m_saveButton;

    QSpinBox* m_kernelSizeSpinBox;
    QDoubleSpinBox* m_sigmaSpinBox;

    cv::Mat m_originalImage;
    cv::Mat m_2DFilteredImage;
    cv::Mat m_separableFilteredImage;
    cv::Mat m_differenceImage;

    QString m_currentImagePath;
};

#endif // MAINWINDOW_H
