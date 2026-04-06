// Khai báo chân kết nối encoder
const int encoderPinA = 2; // Chân A
const int encoderPinB = 3; // Chân B

// Biến lưu trữ trạng thái trước đó của encoder
int lastEncoderA = LOW;
int lastEncoderB = LOW;

// Biến đếm số xung
volatile long encoderCount = 0;
unsigned long lastTime = 0;
float frequency = 0.0;

void readEncoder() {
  int encoderA = digitalRead(encoderPinA);
  int encoderB = digitalRead(encoderPinB);

  // Kiểm tra xem xung tăng hay giảm
  if (encoderA != lastEncoderA) {
    if (encoderB != encoderA) {
      encoderCount++;
    } else {
      encoderCount--;
    }
  }

  // Lưu trạng thái hiện tại
  lastEncoderA = encoderA;
  lastEncoderB = encoderB;
}

void setup() {
  Serial.begin(9600);
  pinMode(encoderPinA, INPUT);
  pinMode(encoderPinB, INPUT);
  attachInterrupt(digitalPinToInterrupt(encoderPinA), readEncoder, CHANGE);
}

void loop() {
  // Logic chương trình chính của bạn ở đây
  unsigned long currentTime = millis();
  // Tính thời gian kể từ lần cuối cùng gửi dữ liệu
  float deltaTime = (currentTime - lastTime) / 1000.0; // Chuyển đổi sang giây

  // Tính tốc độ (số xung trên giây)
  frequency = (float)encoderCount / deltaTime ;

  // Reset biến đếm và thời gian
  encoderCount = 0;
  lastTime = currentTime;

  // In ra tốc độ
  Serial.println(frequency);

  // Đợi một chút trước khi lặp lại
  delay(50); // Giảm độ trễ giữa các lần gửi dữ liệu để Serial Plotter hiển thị mượt mà hơn
}
