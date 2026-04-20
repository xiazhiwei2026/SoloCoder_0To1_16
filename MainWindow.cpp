#include "MainWindow.h"
#include "GaussianFilter.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QGroupBox>
#include <QScrollArea>
#include <QElapsedTimer>
#include <QDir>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setupUI();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);

    QGroupBox* controlGroup = new QGroupBox(tr("Control Parameters"));
    QHBoxLayout* controlLayout = new QHBoxLayout(controlGroup);

    m_loadButton = new QPushButton(tr("Load Image"));
    connect(m_loadButton, &QPushButton::clicked, this, &MainWindow::loadImage);

    QLabel* kernelLabel = new QLabel(tr("Kernel Size:"));
    m_kernelSizeSpinBox = new QSpinBox();
    m_kernelSizeSpinBox->setRange(3, 31);
    m_kernelSizeSpinBox->setValue(5);
    m_kernelSizeSpinBox->setSingleStep(2);

    QLabel* sigmaLabel = new QLabel(tr("Sigma:"));
    m_sigmaSpinBox = new QDoubleSpinBox();
    m_sigmaSpinBox->setRange(0.1, 10.0);
    m_sigmaSpinBox->setValue(1.0);
    m_sigmaSpinBox->setSingleStep(0.1);

    m_filterButton = new QPushButton(tr("Gaussian Filter"));
    connect(m_filterButton, &QPushButton::clicked, this, &MainWindow::applyGaussianFilters);

    m_compareButton = new QPushButton(tr("Compare"));
    connect(m_compareButton, &QPushButton::clicked, this, &MainWindow::compareResults);

    m_saveButton = new QPushButton(tr("Save Results"));
    connect(m_saveButton, &QPushButton::clicked, this, &MainWindow::saveImages);

    controlLayout->addWidget(m_loadButton);
    controlLayout->addWidget(kernelLabel);
    controlLayout->addWidget(m_kernelSizeSpinBox);
    controlLayout->addWidget(sigmaLabel);
    controlLayout->addWidget(m_sigmaSpinBox);
    controlLayout->addWidget(m_filterButton);
    controlLayout->addWidget(m_compareButton);
    controlLayout->addWidget(m_saveButton);
    controlLayout->addStretch();

    mainLayout->addWidget(controlGroup);

    QGroupBox* displayGroup = new QGroupBox(tr("Image Display"));
    QGridLayout* displayLayout = new QGridLayout(displayGroup);

    QLabel* originalTitle = new QLabel(tr("Original"));
    originalTitle->setAlignment(Qt::AlignCenter);
    QLabel* filter2DTitle = new QLabel(tr("2D Gaussian"));
    filter2DTitle->setAlignment(Qt::AlignCenter);
    QLabel* separableTitle = new QLabel(tr("Separable Gaussian"));
    separableTitle->setAlignment(Qt::AlignCenter);
    QLabel* differenceTitle = new QLabel(tr("Difference"));
    differenceTitle->setAlignment(Qt::AlignCenter);

    displayLayout->addWidget(originalTitle, 0, 0);
    displayLayout->addWidget(filter2DTitle, 0, 1);
    displayLayout->addWidget(separableTitle, 0, 2);
    displayLayout->addWidget(differenceTitle, 0, 3);

    m_originalLabel = new QLabel();
    m_originalLabel->setMinimumSize(400, 300);
    m_originalLabel->setAlignment(Qt::AlignCenter);
    m_originalLabel->setStyleSheet("QLabel { background-color : lightgray; border: 2px solid gray; }");
    m_originalLabel->setText(tr("Please load an image"));

    m_2DFilterLabel = new QLabel();
    m_2DFilterLabel->setMinimumSize(400, 300);
    m_2DFilterLabel->setAlignment(Qt::AlignCenter);
    m_2DFilterLabel->setStyleSheet("QLabel { background-color : lightgray; border: 2px solid gray; }");
    m_2DFilterLabel->setText(tr("Waiting for filter"));

    m_separableFilterLabel = new QLabel();
    m_separableFilterLabel->setMinimumSize(400, 300);
    m_separableFilterLabel->setAlignment(Qt::AlignCenter);
    m_separableFilterLabel->setStyleSheet("QLabel { background-color : lightgray; border: 2px solid gray; }");
    m_separableFilterLabel->setText(tr("Waiting for filter"));

    m_differenceLabel = new QLabel();
    m_differenceLabel->setMinimumSize(400, 300);
    m_differenceLabel->setAlignment(Qt::AlignCenter);
    m_differenceLabel->setStyleSheet("QLabel { background-color : lightgray; border: 2px solid gray; }");
    m_differenceLabel->setText(tr("Waiting for compare"));

    displayLayout->addWidget(m_originalLabel, 1, 0);
    displayLayout->addWidget(m_2DFilterLabel, 1, 1);
    displayLayout->addWidget(m_separableFilterLabel, 1, 2);
    displayLayout->addWidget(m_differenceLabel, 1, 3);

    m_2DTimeLabel = new QLabel(tr("Time: -- ms"));
    m_2DTimeLabel->setAlignment(Qt::AlignCenter);
    m_separableTimeLabel = new QLabel(tr("Time: -- ms"));
    m_separableTimeLabel->setAlignment(Qt::AlignCenter);

    displayLayout->addWidget(m_2DTimeLabel, 2, 1);
    displayLayout->addWidget(m_separableTimeLabel, 2, 2);

    mainLayout->addWidget(displayGroup);

    setCentralWidget(centralWidget);
    setWindowTitle(tr("Gaussian Filter Comparison Demo"));
    resize(1700, 800);
}

void MainWindow::loadImage()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        tr("Open Image"), "",
        tr("Image Files (*.png *.jpg *.jpeg *.bmp *.tif *.tiff)"));

    if (fileName.isEmpty()) {
        return;
    }

    m_originalImage = cv::imread(fileName.toStdString());
    if (m_originalImage.empty()) {
        QMessageBox::critical(this, tr("Error"), tr("Cannot load image!"));
        return;
    }

    m_currentImagePath = fileName;
    clearAllImages();
    displayImage(m_originalLabel, m_originalImage);
}

void MainWindow::applyGaussianFilters()
{
    if (m_originalImage.empty()) {
        QMessageBox::warning(this, tr("Warning"), tr("Please load an image first!"));
        return;
    }

    int kernelSize = m_kernelSizeSpinBox->value();
    double sigma = m_sigmaSpinBox->value();

    QElapsedTimer timer;

    timer.start();
    m_2DFilteredImage = GaussianFilter::apply2DGaussianFilter(m_originalImage, kernelSize, sigma);
    qint64 time2D = timer.elapsed();

    timer.start();
    m_separableFilteredImage = GaussianFilter::applySeparableGaussianFilter(m_originalImage, kernelSize, sigma);
    qint64 timeSeparable = timer.elapsed();

    displayImage(m_2DFilterLabel, m_2DFilteredImage);
    displayImage(m_separableFilterLabel, m_separableFilteredImage);

    m_2DTimeLabel->setText(tr("Time: %1 ms").arg(time2D));
    m_separableTimeLabel->setText(tr("Time: %1 ms").arg(timeSeparable));
}

void MainWindow::compareResults()
{
    if (m_2DFilteredImage.empty() || m_separableFilteredImage.empty()) {
        QMessageBox::warning(this, tr("Warning"), tr("Please apply Gaussian filter first!"));
        return;
    }

    m_differenceImage = GaussianFilter::computeDifference(m_2DFilteredImage, m_separableFilteredImage);

    if (m_differenceImage.empty()) {
        QMessageBox::critical(this, tr("Error"), tr("Difference computation failed!"));
        return;
    }

    displayImage(m_differenceLabel, m_differenceImage);
}

void MainWindow::saveImages()
{
    if (m_2DFilteredImage.empty() || m_separableFilteredImage.empty()) {
        QMessageBox::warning(this, tr("Warning"), tr("No results to save!"));
        return;
    }

    QString dirPath = QFileDialog::getExistingDirectory(this, tr("Select Save Directory"));
    if (dirPath.isEmpty()) {
        return;
    }

    QDir dir(dirPath);
    QString baseName = "result";

    if (!m_2DFilteredImage.empty()) {
        QString fileName = dir.filePath(baseName + "_2D_filtered.png");
        cv::imwrite(fileName.toStdString(), m_2DFilteredImage);
    }

    if (!m_separableFilteredImage.empty()) {
        QString fileName = dir.filePath(baseName + "_separable_filtered.png");
        cv::imwrite(fileName.toStdString(), m_separableFilteredImage);
    }

    if (!m_differenceImage.empty()) {
        QString fileName = dir.filePath(baseName + "_difference.png");
        cv::imwrite(fileName.toStdString(), m_differenceImage);
    }

    QMessageBox::information(this, tr("Success"), tr("Images saved to: %1").arg(dirPath));
}

void MainWindow::clearAllImages()
{
    m_2DFilteredImage.release();
    m_separableFilteredImage.release();
    m_differenceImage.release();

    m_2DFilterLabel->setText(tr("Waiting for filter"));
    m_separableFilterLabel->setText(tr("Waiting for filter"));
    m_differenceLabel->setText(tr("Waiting for compare"));

    m_2DTimeLabel->setText(tr("Time: -- ms"));
    m_separableTimeLabel->setText(tr("Time: -- ms"));
}

QImage MainWindow::cvMatToQImage(const cv::Mat& mat)
{
    if (mat.empty()) {
        return QImage();
    }

    switch (mat.type()) {
    case CV_8UC1: {
        QImage image(mat.data, mat.cols, mat.rows, mat.step, QImage::Format_Grayscale8);
        return image.copy();
    }
    case CV_8UC3: {
        cv::Mat rgb;
        cv::cvtColor(mat, rgb, cv::COLOR_BGR2RGB);
        QImage image(rgb.data, rgb.cols, rgb.rows, rgb.step, QImage::Format_RGB888);
        return image.copy();
    }
    default:
        return QImage();
    }
}

void MainWindow::displayImage(QLabel* label, const cv::Mat& image)
{
    if (image.empty()) {
        label->setText(tr("No image"));
        return;
    }

    QImage qImage = cvMatToQImage(image);
    if (qImage.isNull()) {
        label->setText(tr("Display failed"));
        return;
    }

    QPixmap pixmap = QPixmap::fromImage(qImage);
    QSize labelSize = label->minimumSize();
    if (labelSize.width() <= 0 || labelSize.height() <= 0) {
        labelSize = QSize(400, 300);
    }
    label->setPixmap(pixmap.scaled(labelSize, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    label->adjustSize();
}
