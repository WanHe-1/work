
import cv2
import serial
import time
import os

SERIAL_PORT = "COM3"
BAUD_RATE = 9600

VIDEO_PATH = "1.mp4"

playing = False

ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.1)

time.sleep(2)

print("begin...")
print("等待按钮触发...")


def play_video(video_path):

    global playing

    if not os.path.exists(video_path):
        print("找不到视频:", video_path)
        return

    playing = True

    cap = cv2.VideoCapture(video_path)

    if not cap.isOpened():
        print("err:", video_path)
        playing = False
        return

    print("正在播放:", video_path)

    while True:

        ret, frame = cap.read()

        if not ret:
            break

        cv2.imshow("Video Player", frame)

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

            play_video(VIDEO_PATH)
