#include <PID_v1.h>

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

// Biến PID
double Setpoint = 12.0;
double Input, Output;
double Kp = 3, Ki = 0.01, Kd = 0.0;
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd, DIRECT);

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

  // Khởi tạo PID
  myPID.SetMode(AUTOMATIC);
}

void loop() {
  // Logic chương trình chính của bạn ở đây
  unsigned long currentTime = millis();
  // Tính thời gian kể từ lần cuối cùng gửi dữ liệu
  float deltaTime = (currentTime - lastTime) / 1000.0; // Chuyển đổi sang giây

  // Tính tốc độ (số vòng trên giây)
  frequency = (float)encoderCount / (deltaTime * 2 * PI * 32.5); // Chuyển đổi từ xung/giây sang vòng/giây

  // Đặt giá trị Input cho PID là tốc độ đo được
  Input = frequency;

  // Tính toán tín hiệu điều khiển PID
  myPID.Compute();

  // In ra tốc độ và tín hiệu điều khiển
  Serial.print("Số vòng trên giây: ");
  Serial.println(frequency);
  Serial.print("Control Signal: ");
  Serial.println(Output);

  // Gửi dữ liệu tới Serial Plotter
  Serial.print(frequency);
  Serial.print(',');
  Serial.println(Setpoint);

  // Đặt lại biến đếm và thời gian
  encoderCount = 0;
  lastTime = currentTime;

  // Đợi một chút trước khi lặp lại
  delay(10); // Giảm độ trễ giữa các lần gửi dữ liệu để Serial Plotter hiển thị mượt mà hơn
}
