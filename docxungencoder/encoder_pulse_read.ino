// Khai báo chân kết nối encoder
const int encoderPinA = 2; // Chân A
const int encoderPinB = 3; // Chân B

// Biến lưu trữ trạng thái trước đó của encoder
int lastEncoderA = LOW;
int lastEncoderB = LOW;

// Biến đếm số xung
long encoderCount = 0;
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
  Serial.begin(115200);
  pinMode(encoderPinA, INPUT);
  pinMode(encoderPinB, INPUT);
  attachInterrupt(digitalPinToInterrupt(encoderPinA), readEncoder, CHANGE);
}

void loop() {
  // Logic chương trình chính của bạn ở đây
  // Ví dụ: In ra giá trị đếm xung từ encoder
  Serial.print("Encoder Count: ");
  Serial.println(encoderCount);
  delay(100); // Đợi 100ms để tránh đọc quá nhanh
}


