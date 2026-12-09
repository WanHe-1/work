
import cv2
import serial
import time
import os

# 修改为 Arduino 对应的串口
SERIAL_PORT = "COM3"
BAUD_RATE = 9600

# 视频列表
videos = ["1.mp4", "2.mp4", "3.mp4"]

# 当前播放序号
video_index = 0

# 是否正在播放
playing = False

# 初始化串口
ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.1)

time.sleep(2)

print("系统启动，等待按钮按下...")

def play_video(video_path):

    global playing

    if not os.path.exists(video_path):
        print("找不到视频:", video_path)
        return

    playing = True

    cap = cv2.VideoCapture(video_path)

    if not cap.isOpened():
        print("视频打开失败:", video_path)
        playing = False
        return

    print("正在播放:", video_path)

    while True:

        ret, frame = cap.read()

        if not ret:
            break

        cv2.imshow("Video Player", frame)

        # 按 ESC 可以提前结束视频
        if cv2.waitKey(1) & 0xFF == 27:
            break

    cap.release()
    cv2.destroyAllWindows()

    playing = False

    print("视频播放结束，等待下一次按键...")


while True:

    if ser.in_waiting > 0:

        command = ser.readline().decode(
            "utf-8", errors="ignore"
        ).strip()

        if command == "NEXT" and not playing:

            video_path = videos[video_index]

            play_video(video_path)

            video_index += 1

            # 播放完3个视频后重新等待
            if video_index >= len(videos):
                video_index = 0
                print("三个视频播放完成，重新进入等待状态")
