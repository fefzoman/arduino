import processing.serial.*;

// Скопируйте сюда имя порта UNO из Arduino IDE, например /dev/cu.usbmodem14101.
final String PORT_NAME = "";
Serial arduinoPort;
int hueValue = 0;
String status = "Укажите PORT_NAME в скетче и запустите снова";

void setup() {
  size(640, 400);
  colorMode(HSB, 255);
  println("Доступные порты:");
  printArray(Serial.list());
  if (!PORT_NAME.isEmpty()) {
    try {
      arduinoPort = new Serial(this, PORT_NAME, 9600);
      arduinoPort.clear();
      status = "Поверните потенциометр";
    } catch (RuntimeException error) {
      status = "Порт недоступен: проверьте имя и закройте Serial Monitor";
      println(error.getMessage());
    }
  }
}

void draw() {
  // Читаем все накопленные байты: цвет показывает последнее значение.
  if (arduinoPort != null) {
    while (arduinoPort.available() > 0) {
      int nextValue = arduinoPort.read();
      if (nextValue >= 0) hueValue = nextValue;
    }
  }
  background(hueValue, 210, 230);
  // Учебный знак бесконечности с плюс/минус рисуется локально, без загрузки PNG.
  noFill();
  stroke(0, 0, 255);
  strokeWeight(14);
  bezier(320, 180, 150, 20, 120, 340, 320, 180);
  bezier(320, 180, 490, 20, 520, 340, 320, 180);
  strokeWeight(6);
  line(190, 180, 230, 180);
  line(410, 180, 450, 180);
  line(430, 160, 430, 200);
  fill(0, 0, 255);
  noStroke();
  textAlign(CENTER);
  textSize(30);
  text("ARDUINO", width / 2, 295);
  textSize(16);
  text("Byte / байт: " + hueValue, width / 2, 330);
  textSize(13);
  text(status, width / 2, 375);
}
