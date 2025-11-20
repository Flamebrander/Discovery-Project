#include <ArduinoGraphics.h>
#include <Arduino_LED_Matrix.h>
#include <iostream>
#include <vector>
#include <string>
 #include <cstdlib>
ArduinoLEDMatrix matrix;

int first = 15;
int olD[5];
std::vector<int> value;

byte frameNull[5][3] = {
  {0, 0, 0},
  {0, 0, 0},
  {0, 0, 0},
  {0, 0, 0},
  {0, 0, 0}
};

byte frame0[5][3] = {
  {1, 1, 1},
  {1, 0, 1},
  {1, 0, 1},
  {1, 0, 1},
  {1, 1, 1}
};


byte frame1[5][3] = {
  {0, 1, 0},
  {0, 1, 0},
  {0, 1, 0},
  {0, 1, 0},
  {0, 1, 0}
};

byte frame2[5][3] = {
  {1, 1, 1},
  {0, 0, 1},
  {1, 1, 1},
  {1, 0, 0},
  {1, 1, 1}
};

byte frame3[5][3] = {
  {1, 1, 1},
  {0, 0, 1},
  {1, 1, 1},
  {0, 0, 1},
  {1, 1, 1}
};

byte frame4[5][3] = {
  {0, 0, 1},
  {0, 1, 1},
  {1, 1, 1},
  {0, 0, 1},
  {0, 0, 1}
};

byte frame5[5][3] = {
  {1, 1, 1},
  {1, 0, 0},
  {1, 1, 1},
  {0, 0, 1},
  {1, 1, 1}
};

byte frame6[5][3] = {
  {1, 1, 1},
  {1, 0, 0},
  {1, 1, 1},
  {1, 0, 1},
  {1, 1, 1}
};

byte frame7[5][3] = {
  {1, 1, 1},
  {0, 0, 1},
  {0, 1, 0},
  {0, 1, 0},
  {0, 1, 0}
};

byte frame8[5][3] = {
  {1, 1, 1},
  {1, 0, 1},
  {1, 1, 1},
  {1, 0, 1},
  {1, 1, 1}
};

byte frame9[5][3] = {
  {1, 1, 1},
  {1, 0, 1},
  {1, 1, 1},
  {0, 0, 1},
  {0, 0, 1}
  };

byte frameNeg[5][3]= {
  {0, 0, 0},
  {0, 0, 0},
  {1, 1, 1},
  {0, 0, 0},
  {0, 0, 0},
};

byte pick[8][12];

byte getPick(char num, int x, int y){
  y = 2-y;
  x = 4-x;
  switch(num){
    case '0':
      return frame0[x][y];
    case '1':
     return frame1[x][y];
    case '2':
      return frame2[x][y];
    case '3':
      return frame3[x][y];
    case '4':
      return frame4[x][y];
    case '5':
      return frame5[x][y];
    case '6':
      return frame6[x][y];
    case '7':
      return frame7[x][y];
    case '8':
      return frame8[x][y];
    case '9':
      return frame9[x][y];
    case '-':
      return frameNeg[x][y];
    default:
    return frameNull[x][y];
  }
}


void setup() {
  // put your setup code here, to run once:
  pinMode(0, INPUT_PULLUP);
  pinMode(1, INPUT_PULLUP);
  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  pinMode(4, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  matrix.begin();
}



void loop() {
  for (int i = 0; i < 2; i++){
    if (digitalDown(i)){
      collectNumber(i);
    }
  }

  if (digitalDown(3)){
    first += numValue();
    value.clear();
  } else if (digitalDown(4)){
    first -= numValue();
    value.clear();
  } else if (digitalDown(2)){
    first *= numValue();
    value.clear();
  }


  Serial.print("current value: ");
  for (int i = 0; i < value.size(); i++){
    Serial.print(value[i]);
  }
  Serial.println("");
  Serial.println(first);
  delay(500);

  int input = numValue();
  int outputVal = first;
  if(value.size() > 0){
    outputVal = input;
  }
  std::string output = std::to_string(outputVal);
    //Serial.println(output.length());
  createOutput(output);
  matrix.renderBitmap(pick, 8, 12);
  
  
  
}

void createOutput(std::string a){
  //Serial.print(a.length());
  for(int i = 0; i < 4; i++){
    //Serial.println("i" + i);
    char c;
    if (i < a.length()){
      c = a[a.length()-1-i];
    } else {
      c = 'z';
    }
    for(int j = 0; j < 5; j++){
      for (int k = 0; k < 3; k++){
        pick[j][i*3 + k] = getPick(c, j, k);
        //Serial.print(getPick(a[i], j, k));
      }
      //Serial.println("k");
    }
  }
}

void collectNumber(int a){
  value.push_back(a);
}

int numValue(){
  int num = 0;
  for (int i = 0; i <value.size(); i++){
    num*=2;
    num += value[i];
  }
  return num;
}

bool digitalDown(int n){
  if(digitalRead(n)!= olD[n]){
    olD[n] = digitalRead(n);
    if (digitalRead(n) == 0){
      return true;
    } 
  }
  return false;
}



