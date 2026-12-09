
import cv2
import serial
import threading
import time

SERIAL_PORT = "COM3"
BAUD_RATE = 9600

CAMERA_INDEX = 0

# 人脸识别间隔
DETECT_INTERVAL = 20

camera_enabled = False
camera_lock = threading.Lock()

# 是否处于等待状态
waiting = False
next_detect_time = 0

face_detector = cv2.CascadeClassifier(
    cv2.data.haarcascades +
    "haarcascade_frontalface_default.xml"
)


def serial_listener(ser):

    global camera_enabled
    global waiting
    global next_detect_time

    while True:

        try:
            data = ser.readline().decode(
                "utf-8",
                errors="ignore"
            ).strip()

            if data == "1":

                with camera_lock:
                    camera_enabled = True

                print("NFC 验证成功，开启摄像头")

            elif data == "2":

                with camera_lock:
                    camera_enabled = False
                    waiting = False
                    next_detect_time = 0

                print("NFC 验证失败，关闭摄像头")

        except Exception as e:

            print("串口读取错误：", e)
            break


def main():

    global camera_enabled
    global waiting
    global next_detect_time

    ser = serial.Serial(
        SERIAL_PORT,
        BAUD_RATE,
        timeout=0.2
    )

    time.sleep(2)

    print("Arduino 连接成功")
    print("等待 NFC 卡片验证...")

    serial_thread = threading.Thread(
        target=serial_listener,
        args=(ser,),
        daemon=True
    )

    serial_thread.start()

    cap = None

    try:

        while True:

            with camera_lock:
                enabled = camera_enabled

            # NFC 成功，开启摄像头
            if enabled and cap is None:

                cap = cv2.VideoCapture(CAMERA_INDEX)

                if not cap.isOpened():

                    print("摄像头打开失败！")

                    cap.release()
                    cap = None

                    time.sleep(0.5)
                    continue

                print("摄像头已开启")

            # NFC 失败，关闭摄像头
            if not enabled and cap is not None:

                cap.release()
                cap = None

                waiting = False
                next_detect_time = 0

                cv2.destroyAllWindows()

                print("摄像头已关闭")

            if cap is None:

                time.sleep(0.05)
                continue

            ret, frame = cap.read()

            if not ret:
                continue

            current_time = time.time()

            # 只有不在等待状态时才检测人脸
            if not waiting:

                gray = cv2.cvtColor(
                    frame,
                    cv2.COLOR_BGR2GRAY
                )

                faces = face_detector.detectMultiScale(
                    gray,
                    scaleFactor=1.1,
                    minNeighbors=5,
                    minSize=(80, 80)
                )

                # 检测到人脸，只触发一次
                if len(faces) > 0:

                    waiting = True
                    next_detect_time = (
                        current_time + DETECT_INTERVAL
                    )

                    print("检测到人脸！暂停检测20秒")

                    # 显示本次检测结果
                    for (x, y, w, h) in faces:

                        cv2.rectangle(
                            frame,
                            (x, y),
                            (x+w, y+h),
                            (0, 255, 0),
                            2
                        )

                        cv2.putText(
                            frame,
                            "FACE DETECTED",
                            (x, y-10),
                            cv2.FONT_HERSHEY_SIMPLEX,
                            0.8,
                            (0, 255, 0),
                            2
                        )

            else:

                # 20秒倒计时
                remaining = max(
                    0,
                    int(next_detect_time - current_time + 0.99)
                )

                cv2.putText(
                    frame,
                    f"WAIT: {remaining}s",
                    (20, 40),
                    cv2.FONT_HERSHEY_SIMPLEX,
                    1,
                    (0, 255, 255),
                    2
                )

                # 等待结束，恢复检测
                if current_time >= next_detect_time:

                    waiting = False

                    print("20秒结束，恢复人脸检测")

            cv2.imshow(
                "Face Detection",
                frame
            )

            # 按 Q 退出
            if cv2.waitKey(1) & 0xFF == ord("q"):
                break

    finally:

        if cap is not None:
            cap.release()

        ser.close()

        cv2.destroyAllWindows()


if __name__ == "__main__":
    main()
