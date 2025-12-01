import cv2
import urllib.request
import numpy as np
import time

# URL de la ESP32-CAM (baja resolución)
url = 'http://10.136.254.88/cam-lo.jpg'
winName = 'ESP32 CAMERA'
cv2.namedWindow(winName, cv2.WINDOW_AUTOSIZE)

# Cargar nombres de clases COCO
classNames = []
classFile = 'coco.names'
with open(classFile, 'rt') as f:
    classNames = f.read().rstrip('\n').split('\n')

# Cargar modelo SSD MobileNet
configPath = 'ssd_mobilenet_v3_large_coco_2020_01_14.pbtxt'
weightsPath = 'frozen_inference_graph.pb'

net = cv2.dnn_DetectionModel(weightsPath, configPath)
net.setInputSize(320, 320)
net.setInputScale(1.0 / 127.5)
net.setInputMean((127.5, 127.5, 127.5))
net.setInputSwapRB(True)

while True:
    try:
        # Obtener imagen de ESP32-CAM
        imgResponse = urllib.request.urlopen(url, timeout=1)
        imgNp = np.array(bytearray(imgResponse.read()), dtype=np.uint8)
        img = cv2.imdecode(imgNp, cv2.IMREAD_COLOR)
    except:
        print("Frame perdido")
        time.sleep(0.03)
        continue

    # Rotación si hace falta
    img = cv2.rotate(img, cv2.ROTATE_180)

    # Detectar objetos
    classIds, confs, bbox = net.detect(img, confThreshold=0.5)

    if len(classIds) != 0:
        for classId, confidence, box in zip(classIds.flatten(), confs.flatten(), bbox):

            # --- SOLO PERSONAS (classId == 1 en COCO) ---
            if classId != 1:
                continue

            cv2.rectangle(img, box, color=(0, 255, 0), thickness=3)
            cv2.putText(img, "PERSONA", (box[0]+10, box[1]+30),
                        cv2.FONT_HERSHEY_COMPLEX, 1, (0, 255, 0), 2)

    # Mostrar imagen tal cual llega (QVGA)
    cv2.imshow(winName, img)

    if cv2.waitKey(5) & 0xFF == 27:  # ESC para salir
        break

cv2.destroyAllWindows()



