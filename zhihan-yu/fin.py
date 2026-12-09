import cv2
import serial
import threading
import time

SERIAL_PORT = "COM3"
BAUD_RATE = 9600
CAMERA_INDEX = 0

camera_enabled = False
camera_lock = threading.Lock()


def serial_listener(ser):
    global camera_enabled

    while True:
        try:
            data = ser.readline().decode(
                "utf-8", errors="ignore"
            ).strip()

            if data == "1":
                with camera_lock:
                    camera_enabled = True
                print("succ")

            elif data == "2":
                with camera_lock:
                    camera_enabled = False
                print("err")

        except Exception as e:
            print("err：", e)
            break


def main():
    global camera_enabled

    ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.2)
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

            # 收到1，开启摄像头
            if enabled and cap is None:
                cap = cv2.VideoCapture(CAMERA_INDEX)

                if not cap.isOpened():
                    print("摄像头打开失败！")
                    cap.release()
                    cap = None
                    time.sleep(0.5)
                    continue

                print("摄像头已开启")

            # 收到2，关闭摄像头
            if not enabled and cap is not None:
                cap.release()
                cap = None
                cv2.destroyAllWindows()
                print("摄像头已关闭")

            # 摄像头未开启时等待
            if cap is None:
                time.sleep(0.05)
                continue

            # 只显示摄像头画面，不进行任何检测
            ret, frame = cap.read()

            if not ret:
                continue

            cv2.imshow("Camera", frame)

            # 按 Q 退出程序
            if cv2.waitKey(1) & 0xFF == ord("q"):
                break

    finally:
        if cap is not None:
            cap.release()

        ser.close()
        cv2.destroyAllWindows()


if __name__ == "__main__":
    main()
