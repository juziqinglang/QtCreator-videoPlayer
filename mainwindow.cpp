#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDir>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    mediaPlayerInit();
    scanVideoFiles();

    connect(videoPlayer, SIGNAL(stateChanged(QMediaPlayer::State)),
            this, SLOT(videoPlayerStateChange(QMediaPlayer::State)));
    connect(videoPlayer, SIGNAL(durationChanged(qint64)),
            this, SLOT(videoPlayerDurationChange(qint64)));
    connect(videoPlayer, SIGNAL(positionChanged(qint64)),
            this, SLOT(videoPlayerPositionChange(qint64)));
    connect(mediaPlaylist, SIGNAL(currentIndexChanged(int)),
            this, SLOT(mediaPlaylistCurrentIndexChange(int)));

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::scanVideoFiles()
{
    QDir dir(QCoreApplication::applicationDirPath() + "/myVideo");
    QDir dirabsolutePath(dir.absolutePath()) ;

    if(dirabsolutePath.exists())
    {
        QStringList filter;
        filter << "*.mp4" << "*.mkv" << "*.wmv" << "*.avi";
        QFileInfoList files = dirabsolutePath.
                entryInfoList(filter, QDir::Files);
        for(int i = 0; i < files.count(); i++)
        {
            MediaObjectInfo info;
            QString fileName = QString::fromUtf8(files.at(i).
            fileName().toUtf8().data());

            info.fileName = fileName;
            info.filePath = QString::fromUtf8(files.at(i).
                            filePath().toUtf8().data());

            if(mediaPlaylist->addMedia(
                        QUrl::fromLocalFile(info.filePath)))
            {
                mediaObjectInfo.append(info);
                ui->listWidget->addItem(info.fileName);
            }
            else
            {
                qDebug() << mediaPlaylist->errorString()
                            .toUtf8().data() << endl;
                qDebug() << "Error number:"
                         << mediaPlaylist->error() << endl;
            }
        }

    }
}

void MainWindow::mediaPlayerInit()
{
    videoPlayer = new QMediaPlayer(this);
    mediaPlaylist = new QMediaPlaylist(this);

    mediaPlaylist->clear();
    videoPlayer->setPlaylist(mediaPlaylist);
    videoPlayer->setVideoOutput(ui->videoWidget);
    mediaPlaylist->setPlaybackMode(QMediaPlaylist::Loop);
    videoPlayer->setVolume(50);

}

void MainWindow::videoPlayerStateChange(QMediaPlayer::State state)
{
    switch(state)
    {
    case QMediaPlayer::StoppedState:
        ui->btn_play->setChecked(false);
        break;
    case QMediaPlayer::PlayingState:
        ui->btn_play->setChecked(true);
        break;
    case QMediaPlayer::PausedState:
        ui->btn_play->setChecked(false);
        break;
    }
}
void MainWindow::videoPlayerDurationChange(qint64 duration)
{
    ui->durationSlider->setRange(0, duration / 1000);
    int second = duration / 1000;
    int minute = second / 60;
    second %= 60;

    QString mediaDuration;
    mediaDuration.clear();
    if(minute >= 10)
    {
        mediaDuration = QString::number(minute, 10);
    }
    else
    {
        mediaDuration = "0" + QString::number(minute, 10);
    }
    if(second >= 10)
    {
        mediaDuration = mediaDuration + ":" + QString::number(second, 10);
    }
    else
    {
        mediaDuration = mediaDuration + ":0" + QString::number(second, 10);
    }
    ui->label_2->setText("/" + mediaDuration);
}

void MainWindow::videoPlayerPositionChange(qint64 position)
{
    if(!ui->durationSlider->isSliderDown())
    {
        ui->durationSlider->setValue(position / 1000);
    }
    int second = position / 1000;
    int minute = second / 60;
    second %= 60;

    QString mediaPosition;
    mediaPosition.clear();
    if(minute >= 10)
    {
        mediaPosition = QString::number(minute, 10);
    }
    else
    {
        mediaPosition = "0" + QString::number(minute, 10);
    }
    if(second >= 10)
    {
        mediaPosition = mediaPosition + ":" + QString::number(second, 10);
    }
    else
    {
        mediaPosition = mediaPosition + ":0" + QString::number(second, 10);
    }
    ui->label->setText(mediaPosition);
}

void MainWindow::mediaPlaylistCurrentIndexChange(int index)
{
    if(index == -1)
    {
        return;
    }
    ui->listWidget->setCurrentRow(index);
}

void MainWindow::on_btn_play_clicked()
{
    int state = videoPlayer->state();
    switch(state)
    {
        case QMediaPlayer::StoppedState:
            videoPlayer->play();
            break;
        case QMediaPlayer::PlayingState:
            videoPlayer->pause();
            break;
        case QMediaPlayer::PausedState:
            videoPlayer->play();
            break;
    }
}

void MainWindow::on_btn_next_clicked()
{
    videoPlayer->stop();
    int count = mediaPlaylist->mediaCount();
    if(count == 0)
    {
        return;
    }
    mediaPlaylist->next();
    videoPlayer->stop();
}

void MainWindow::on_btn_volumedown_clicked()
{
    ui->volumeSlider->setValue(ui->volumeSlider->value() - 5);
    videoPlayer->setVolume(ui->volumeSlider->value());
}

void MainWindow::on_btn_volumeup_clicked()
{
    ui->volumeSlider->setValue(ui->volumeSlider->value() + 5);
    videoPlayer->setVolume(ui->volumeSlider->value());
}

void MainWindow::on_btn_screen_clicked()
{
    if(ui->btn_screen->isChecked())
    {
        ui->videoWidget->setGeometry(0, 0, 1024, 500);
    }
    else
    {
        ui->videoWidget->setGeometry(0, 0, 600, 500);
    }
}

void MainWindow::on_durationSlider_sliderReleased()
{
    videoPlayer->setPosition(ui->durationSlider->value() * 1000);
}

void MainWindow::on_volumeSlider_sliderReleased()
{
    videoPlayer->setVolume(ui->volumeSlider->value());
}

void MainWindow::on_listWidget_itemClicked(QListWidgetItem *item)
{
    videoPlayer->stop();
    mediaPlaylist->setCurrentIndex(ui->listWidget->row(item));
    videoPlayer->play();
}
