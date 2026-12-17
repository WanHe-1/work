
import cv2
import serial
import threading
import time

SERIAL_PORT = "COM5"
BAUD_RATE = 9600
CAMERA_INDEX = 1

camera_enabled = False

def serial_listener(ser):
    global camera_enabled

    while True:
        data = ser.readline().decode("utf-8", errors="ignore").strip()

        if data == "1":
            camera_enabled = True
        elif data == "2":
            camera_enabled = False

def main():
    global camera_enabled
    ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=0.2)
    time.sleep(2)
    threading.Thread(
        target=serial_listener,
        args=(ser,),
        daemon=True
    ).start()
    cap = None
    while True:
        if camera_enabled and cap is None:
            cap = cv2.VideoCapture(CAMERA_INDEX)
        if not camera_enabled and cap is not None:
            cap.release()
            cap = None
            cv2.destroyAllWindows()
        if cap is not None:
            ret, frame = cap.read()
            if ret:
                cv2.imshow("Camera", frame)
        if cv2.waitKey(1) & 0xFF == ord("q"):
            break
    if cap is not None:
        cap.release()
    ser.close()
    cv2.destroyAllWindows()

if __name__ == "__main__":
    main()
