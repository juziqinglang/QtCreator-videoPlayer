#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMediaPlayer>
#include <QMediaPlaylist>
#include <QDebug>
#include <QListWidget>
#include <QVideoWidget>
#include <qvideowidget.h>


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

struct MediaObjectInfo
{
    QString fileName;
    QString filePath;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    QMediaPlayer *videoPlayer;
    QMediaPlaylist *mediaPlaylist;
    QVector<MediaObjectInfo> mediaObjectInfo;

    void scanVideoFiles();
    void mediaPlayerInit();

private slots:
    void videoPlayerStateChange(QMediaPlayer::State);
    void videoPlayerDurationChange(qint64);
    void videoPlayerPositionChange(qint64);
    void mediaPlaylistCurrentIndexChange(int);

    void on_btn_play_clicked();
    void on_btn_next_clicked();
    void on_btn_volumedown_clicked();
    void on_btn_volumeup_clicked();
    void on_btn_screen_clicked();
    void on_durationSlider_sliderReleased();
    void on_volumeSlider_sliderReleased();
    void on_listWidget_itemClicked(QListWidgetItem *item);
};
#endif // MAINWINDOW_H
