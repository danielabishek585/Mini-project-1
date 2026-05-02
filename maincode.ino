#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>
#include <MPU6050.h>
#include <LiquidCrystal_I2C.h>
#include <math.h>

// Create instances for ADXL345
Adafruit_ADXL345_Unified adxl = Adafruit_ADXL345_Unified(12345);
// Create instance for MPU6050
MPU6050 mpu;

// Define buzzer pin
#define BUZZER_PIN 3
#define HW_827_PIN A3
LiquidCrystal_I2C lcd(0x27, 16, 2);

uint8_t smiley[8] = {
  0b00000,
  0b01010,
  0b00000,
  0b00000,
  0b10001,
  0b01110,
  0b00000,
  0b00000,
};
uint8_t smiley2[8] = {
  0b11111,
  0b10101,
  0b11111,
  0b11111,
  0b01110,
  0b10001,
  0b11111,
  0b11111,
};
uint8_t skull[8] = {
  0b00000,
  0b01110,
  0b10101,
  0b11011,
  0b01110,
  0b01110,
  0b00000,
  0b00000,
};
void setup() {
  Serial.begin(9600);
  Wire.begin();

  // Initialize ADXL345
  if (!adxl.begin()) {
    Serial.println("ADXL345 not detected!");
    while (1);
  }
  Serial.println("ADXL345 detected!");

  // Initialize MPU6050
  mpu.initialize();
  if (!mpu.testConnection()) {
    Serial.println("MPU-6050 not detected!");
    while (1)
      ;
  }
  Serial.println("MPU-6050 detected!");

  // Initialize buzzer pin
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(HW_827_PIN, INPUT);
  digitalWrite(BUZZER_PIN, LOW); // Ensure buzzer is off initially
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.createChar(1, smiley); // Create custom smiley character
  lcd.createChar(2, smiley2);
  lcd.createChar(3, skull); 
  lcd.clear();
  lcd.print("Initializing...");
  delay(2000); // Delay for display
  lcd.clear();

}

void loop() {
  // Read data from ADXL345
  sensors_event_t event;
  adxl.getEvent(&event);

  // Store the acceleration values in float variables
  float accelX = event.acceleration.x; // Acceleration in X-axis (m/s^2)
  float accelY = event.acceleration.y; // Acceleration in Y-axis (m/s^2)
  float accelZ = event.acceleration.z; // Acceleration in Z-axis (m/s^2)
  float tot = accelX + accelY + accelZ;

  // Print the total acceleration
  Serial.print(tot);
  Serial.println(" m/s^2");

  // Read data from MPU6050
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Scale raw data to meaningful units
  float scaled_ax = ax / 16384.0;
  float scaled_ay = ay / 16384.0;
  float scaled_az = az / 16384.0;
  float scaled_gx = gx / 131.0;
  float scaled_gy = gy / 131.0;
  float scaled_gz = gz / 131.0;

  // Calculate angles (in degrees) using accelerometer data
  float angle_x = atan2(scaled_ay, scaled_az) * 180 / M_PI;
  float angle_y = atan2(scaled_ax, scaled_az) * 180 / M_PI;

  int hw_827_state = analogRead(HW_827_PIN);

  // Calculate total angular speed
  float angular_speed = sqrt(scaled_gx * scaled_gx + scaled_gy * scaled_gy + scaled_gz * scaled_gz);
  // Display ADXL and MPU6050 values on the LCD
  lcd.setCursor(0, 0); // First row
  lcd.print("ADXL: ");
  lcd.print(tot, 1); // Display ADXL value with 1 decimal
  lcd.print(" ");
  
  lcd.setCursor(0, 1); // Second row
  lcd.print("MPU: ");
  lcd.print(angular_speed, 1); // Display MPU angular speed with 1 decimal
  // Fall detection logic using angle and speed
  if(fabs(hw_827_state)>200){
  if ((angular_speed > 200 || ((angle_x > 40)&&(angle_x < -20)) || ((angle_y > 22)&&(angle_y < -22))) && (tot > 5)) {  // Adjust thresholds as needed (angular_speed > 200 || ((angle_x > 40)&&(angle_x < -20)) || ((angle_y > 22)&&(angle_y < -22)))
    Serial.print(angular_speed);
    Serial.println(" deg/s");
    Serial.println(angle_x);
    Serial.println(angle_y);
    Serial.println(" Fall detected!");
    lcd.print(" ");
    lcd.write(2);
    lcd.print(" ");
    lcd.write(3);
    
    // Activate buzzer
    digitalWrite(BUZZER_PIN, HIGH);
    delay(5000); // Beep duration
    digitalWrite(BUZZER_PIN, LOW);
  } else {
    Serial.print(angular_speed);
    Serial.println(" deg/s");
    Serial.println(angle_x);
    Serial.println(angle_y);
    Serial.println(" No fall detected.");
    lcd.print(" ");
    lcd.write(1);
    lcd.print(" ");
    lcd.write(1);
    lcd.print(" ");
    // Ensure buzzer is off
    digitalWrite(BUZZER_PIN, LOW);
  }
  }else{
    lcd.print(" ");
    lcd.write(2);
    lcd.print(" ");
    lcd.write(3);
    Serial.println(hw_827_state);
    Serial.println("Dead");
    digitalWrite(BUZZER_PIN, HIGH);
    delay(1000);
    Serial.println();
    
  }

 
  Serial.print("HW 827 State: ");
  Serial.println(hw_827_state);
  delay(1000);
  Serial.println();
  
}