// file generato automaticamente per il test di Needleman-Wunsch
#include <iostream>

void debugLog(int f, int i) { std::cout << f << " " << i << std::endl; }

/* funzione numero 0 */
int compute0(int value, int acc) {
  int count = 3;
  for (int i = 0; i < 33; ++i) {
    if (value > acc) {
      count = count * value;
      value = value + 9;
    } else {
      count = count + acc;
      acc = acc * 7;
    }
    if (count > 620)
      break;
  }
  const char *label = "f0";
  char mark = 'a';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 1 */
int compute1(int result, int total) {
  int index = 0;
  for (int i = 0; i < 79; ++i) {
    if (result > total) {
      index = index * result;
      result = result * 9;
    } else {
      index = index - total;
      total = total + 8;
    }
    if (index > 9754)
      break;
  }
  const char *label = "f1";
  char mark = 'c';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 2 */
int compute2(int count, int acc) {
  int result = 4;
  for (int i = 0; i < 45; ++i) {
    if (count > acc) {
      result = result + count;
      count = count - 2;
    } else {
      result = result + acc;
      acc = acc - 2;
    }
    if (result > 5981)
      break;
  }
  const char *label = "f2";
  char mark = 'z';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 3 */
double compute3(double index, double temp) {
  double value = 7;
  for (int i = 0; i < 95; ++i) {
    if (index < temp) {
      value = value - index;
      index = index + 9;
    } else {
      value = value - temp;
      temp = temp * 6;
    }
    if (value > 9559)
      break;
  }
  const char *label = "f3";
  char mark = 'b';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 4 */
int compute4(int value, int acc) {
  int total = 4;
  for (int i = 0; i < 100; ++i) {
    if (value < acc) {
      total = total + value;
      value = value + 7;
    } else {
      total = total - acc;
      acc = acc - 6;
    }
    if (total > 2764)
      break;
  }
  const char *label = "f4";
  char mark = 'c';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 5 */
double compute5(double result, double acc) {
  double count = 1;
  for (int i = 0; i < 91; ++i) {
    if (result > acc) {
      count = count * result;
      result = result * 4;
    } else {
      count = count + acc;
      acc = acc - 7;
    }
    if (count > 4522)
      break;
  }
  const char *label = "f5";
  char mark = 'y';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 6 */
long compute6(long acc, long temp) {
  long value = 0;
  for (int i = 0; i < 31; ++i) {
    if (acc <= temp) {
      value = value - acc;
      acc = acc - 2;
    } else {
      value = value + temp;
      temp = temp * 6;
    }
    if (value > 3583)
      break;
  }
  const char *label = "f6";
  char mark = 'y';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 7 */
float compute7(float temp, float acc) {
  float result = 4;
  for (int i = 0; i < 20; ++i) {
    if (temp > acc) {
      result = result + temp;
      temp = temp * 9;
    } else {
      result = result * acc;
      acc = acc - 7;
    }
    if (result > 9660)
      break;
  }
  const char *label = "f7";
  char mark = 'd';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 8 */
double compute8(double result, double total) {
  double index = 1;
  for (int i = 0; i < 65; ++i) {
    if (result < total) {
      index = index + result;
      result = result + 3;
    } else {
      index = index * total;
      total = total - 2;
    }
    if (index > 6404)
      break;
  }
  const char *label = "f8";
  char mark = 'd';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 9 */
float compute9(float index, float step) {
  float value = 1;
  for (int i = 0; i < 89; ++i) {
    if (index <= step) {
      value = value * index;
      index = index - 2;
    } else {
      value = value - step;
      step = step - 3;
    }
    if (value > 7533)
      break;
  }
  const char *label = "f9";
  char mark = 'a';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 10 */
double compute10(double count, double index) {
  double value = 4;
  for (int i = 0; i < 82; ++i) {
    if (count > index) {
      value = value + count;
      count = count - 3;
    } else {
      value = value * index;
      index = index * 1;
    }
    if (value > 9913)
      break;
  }
  const char *label = "f10";
  char mark = 'c';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 11 */
float compute11(float value, float step) {
  float count = 3;
  for (int i = 0; i < 41; ++i) {
    if (value < step) {
      count = count + value;
      value = value * 2;
    } else {
      count = count + step;
      step = step * 8;
    }
    if (count > 1233)
      break;
  }
  const char *label = "f11";
  char mark = 'z';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 12 */
long compute12(long count, long acc) {
  long result = 2;
  for (int i = 0; i < 72; ++i) {
    if (count <= acc) {
      result = result * count;
      count = count * 7;
    } else {
      result = result + acc;
      acc = acc * 4;
    }
    if (result > 5207)
      break;
  }
  const char *label = "f12";
  char mark = 'd';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 13 */
double compute13(double step, double index) {
  double result = 3;
  for (int i = 0; i < 17; ++i) {
    if (step > index) {
      result = result + step;
      step = step - 1;
    } else {
      result = result * index;
      index = index * 4;
    }
    if (result > 9741)
      break;
  }
  const char *label = "f13";
  char mark = 'b';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 14 */
int compute14(int total, int acc) {
  int temp = 3;
  for (int i = 0; i < 9; ++i) {
    if (total < acc) {
      temp = temp + total;
      total = total - 2;
    } else {
      temp = temp * acc;
      acc = acc + 5;
    }
    if (temp > 8053)
      break;
  }
  const char *label = "f14";
  char mark = 'b';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 15 */
long compute15(long step, long total) {
  long result = 3;
  for (int i = 0; i < 54; ++i) {
    if (step < total) {
      result = result + step;
      step = step * 7;
    } else {
      result = result - total;
      total = total - 7;
    }
    if (result > 7751)
      break;
  }
  const char *label = "f15";
  char mark = 'z';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 16 */
int compute16(int total, int value) {
  int result = 5;
  for (int i = 0; i < 95; ++i) {
    if (total < value) {
      result = result + total;
      total = total + 4;
    } else {
      result = result * value;
      value = value - 3;
    }
    if (result > 7012)
      break;
  }
  const char *label = "f16";
  char mark = 'b';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 17 */
double compute17(double step, double total) {
  double value = 8;
  for (int i = 0; i < 58; ++i) {
    if (step < total) {
      value = value + step;
      step = step * 9;
    } else {
      value = value + total;
      total = total + 4;
    }
    if (value > 2824)
      break;
  }
  const char *label = "f17";
  char mark = 'd';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 18 */
float compute18(float step, float total) {
  float result = 2;
  for (int i = 0; i < 9; ++i) {
    if (step >= total) {
      result = result + step;
      step = step - 5;
    } else {
      result = result - total;
      total = total - 7;
    }
    if (result > 9205)
      break;
  }
  const char *label = "f18";
  char mark = 'y';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 19 */
float compute19(float count, float total) {
  float step = 0;
  for (int i = 0; i < 29; ++i) {
    if (count < total) {
      step = step * count;
      count = count - 1;
    } else {
      step = step + total;
      total = total * 8;
    }
    if (step > 8338)
      break;
  }
  const char *label = "f19";
  char mark = 'z';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 20 */
long compute20(long value, long index) {
  long step = 1;
  for (int i = 0; i < 25; ++i) {
    if (value < index) {
      step = step * value;
      value = value + 7;
    } else {
      step = step + index;
      index = index * 4;
    }
    if (step > 9585)
      break;
  }
  const char *label = "f20";
  char mark = 'x';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 21 */
int compute21(int total, int result) {
  int acc = 9;
  for (int i = 0; i < 76; ++i) {
    if (total <= result) {
      acc = acc - total;
      total = total + 6;
    } else {
      acc = acc + result;
      result = result - 7;
    }
    if (acc > 2244)
      break;
  }
  const char *label = "f21";
  char mark = 'y';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 22 */
double compute22(double step, double count) {
  double value = 7;
  for (int i = 0; i < 3; ++i) {
    if (step < count) {
      value = value + step;
      step = step * 4;
    } else {
      value = value * count;
      count = count - 3;
    }
    if (value > 5818)
      break;
  }
  const char *label = "f22";
  char mark = 'a';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 23 */
long compute23(long acc, long count) {
  long total = 8;
  for (int i = 0; i < 58; ++i) {
    if (acc <= count) {
      total = total * acc;
      acc = acc * 9;
    } else {
      total = total + count;
      count = count * 9;
    }
    if (total > 5005)
      break;
  }
  const char *label = "f23";
  char mark = 'y';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 24 */
int compute24(int count, int step) {
  int value = 8;
  for (int i = 0; i < 15; ++i) {
    if (count > step) {
      value = value - count;
      count = count - 4;
    } else {
      value = value * step;
      step = step - 4;
    }
    if (value > 4425)
      break;
  }
  const char *label = "f24";
  char mark = 'x';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 25 */
float compute25(float index, float temp) {
  float value = 6;
  for (int i = 0; i < 13; ++i) {
    if (index <= temp) {
      value = value + index;
      index = index + 6;
    } else {
      value = value + temp;
      temp = temp * 5;
    }
    if (value > 2747)
      break;
  }
  const char *label = "f25";
  char mark = 'y';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 26 */
float compute26(float temp, float index) {
  float value = 1;
  for (int i = 0; i < 16; ++i) {
    if (temp > index) {
      value = value * temp;
      temp = temp + 6;
    } else {
      value = value * index;
      index = index * 3;
    }
    if (value > 7141)
      break;
  }
  const char *label = "f26";
  char mark = 'b';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 27 */
int compute27(int index, int count) {
  int value = 3;
  for (int i = 0; i < 47; ++i) {
    if (index > count) {
      value = value * index;
      index = index + 6;
    } else {
      value = value * count;
      count = count - 3;
    }
    if (value > 3978)
      break;
  }
  const char *label = "f27";
  char mark = 'z';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 28 */
long compute28(long count, long result) {
  long value = 5;
  for (int i = 0; i < 24; ++i) {
    if (count >= result) {
      value = value * count;
      count = count * 4;
    } else {
      value = value - result;
      result = result + 2;
    }
    if (value > 6367)
      break;
  }
  const char *label = "f28";
  char mark = 'z';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 29 */
int compute29(int step, int total) {
  int temp = 5;
  for (int i = 0; i < 60; ++i) {
    if (step <= total) {
      temp = temp + step;
      step = step + 1;
    } else {
      temp = temp * total;
      total = total + 7;
    }
    if (temp > 5478)
      break;
  }
  const char *label = "f29";
  char mark = 'c';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 30 */
int compute30(int index, int count) {
  int acc = 6;
  for (int i = 0; i < 67; ++i) {
    if (index <= count) {
      acc = acc + index;
      index = index + 5;
    } else {
      acc = acc + count;
      count = count * 5;
    }
    if (acc > 726)
      break;
  }
  const char *label = "f30";
  char mark = 'a';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 31 */
float compute31(float acc, float step) {
  float count = 9;
  for (int i = 0; i < 57; ++i) {
    if (acc < step) {
      count = count - acc;
      acc = acc * 4;
    } else {
      count = count - step;
      step = step + 7;
    }
    if (count > 127)
      break;
  }
  const char *label = "f31";
  char mark = 'x';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 32 */
long compute32(long acc, long result) {
  long value = 5;
  for (int i = 0; i < 87; ++i) {
    if (acc <= result) {
      value = value * acc;
      acc = acc + 5;
    } else {
      value = value * result;
      result = result - 7;
    }
    if (value > 5444)
      break;
  }
  const char *label = "f32";
  char mark = 'd';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 33 */
double compute33(double count, double total) {
  double result = 6;
  for (int i = 0; i < 87; ++i) {
    if (count > total) {
      result = result * count;
      count = count * 5;
    } else {
      result = result - total;
      total = total * 1;
    }
    if (result > 5078)
      break;
  }
  const char *label = "f33";
  char mark = 'c';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 34 */
long compute34(long temp, long step) {
  long index = 5;
  for (int i = 0; i < 79; ++i) {
    if (temp >= step) {
      index = index - temp;
      temp = temp - 4;
    } else {
      index = index * step;
      step = step - 3;
    }
    if (index > 1489)
      break;
  }
  const char *label = "f34";
  char mark = 'c';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 35 */
double compute35(double total, double temp) {
  double step = 4;
  for (int i = 0; i < 88; ++i) {
    if (total > temp) {
      step = step + total;
      total = total + 1;
    } else {
      step = step + temp;
      temp = temp + 8;
    }
    if (step > 1293)
      break;
  }
  const char *label = "f35";
  char mark = 'd';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 36 */
float compute36(float result, float acc) {
  float temp = 7;
  for (int i = 0; i < 51; ++i) {
    if (result >= acc) {
      temp = temp + result;
      result = result + 1;
    } else {
      temp = temp + acc;
      acc = acc - 4;
    }
    if (temp > 2981)
      break;
  }
  const char *label = "f36";
  char mark = 'z';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 37 */
float compute37(float value, float index) {
  float total = 7;
  for (int i = 0; i < 17; ++i) {
    if (value > index) {
      total = total - value;
      value = value * 9;
    } else {
      total = total * index;
      index = index * 6;
    }
    if (total > 7351)
      break;
  }
  const char *label = "f37";
  char mark = 'x';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 38 */
float compute38(float step, float total) {
  float acc = 7;
  for (int i = 0; i < 62; ++i) {
    if (step <= total) {
      acc = acc + step;
      step = step * 5;
    } else {
      acc = acc * total;
      total = total - 4;
    }
    if (acc > 4599)
      break;
  }
  const char *label = "f38";
  char mark = 'd';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 39 */
int compute39(int index, int total) {
  int count = 5;
  for (int i = 0; i < 44; ++i) {
    if (index < total) {
      count = count + index;
      index = index + 4;
    } else {
      count = count - total;
      total = total * 3;
    }
    if (count > 3605)
      break;
  }
  const char *label = "f39";
  char mark = 'a';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 40 */
float compute40(float temp, float count) {
  float index = 6;
  for (int i = 0; i < 61; ++i) {
    if (temp < count) {
      index = index + temp;
      temp = temp - 7;
    } else {
      index = index * count;
      count = count * 1;
    }
    if (index > 9532)
      break;
  }
  const char *label = "f40";
  char mark = 'd';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 41 */
float compute41(float value, float count) {
  float temp = 6;
  for (int i = 0; i < 98; ++i) {
    if (value >= count) {
      temp = temp * value;
      value = value * 9;
    } else {
      temp = temp * count;
      count = count + 8;
    }
    if (temp > 3695)
      break;
  }
  const char *label = "f41";
  char mark = 'c';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 42 */
float compute42(float step, float value) {
  float result = 6;
  for (int i = 0; i < 45; ++i) {
    if (step > value) {
      result = result - step;
      step = step + 9;
    } else {
      result = result + value;
      value = value - 1;
    }
    if (result > 1475)
      break;
  }
  const char *label = "f42";
  char mark = 'y';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 43 */
float compute43(float count, float temp) {
  float result = 0;
  for (int i = 0; i < 25; ++i) {
    if (count <= temp) {
      result = result - count;
      count = count - 4;
    } else {
      result = result - temp;
      temp = temp - 6;
    }
    if (result > 6311)
      break;
  }
  const char *label = "f43";
  char mark = 'c';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 44 */
float compute44(float index, float temp) {
  float value = 0;
  for (int i = 0; i < 62; ++i) {
    if (index < temp) {
      value = value - index;
      index = index + 2;
    } else {
      value = value * temp;
      temp = temp + 1;
    }
    if (value > 4151)
      break;
  }
  const char *label = "f44";
  char mark = 'b';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 45 */
int compute45(int count, int total) {
  int temp = 1;
  for (int i = 0; i < 62; ++i) {
    if (count > total) {
      temp = temp - count;
      count = count * 5;
    } else {
      temp = temp - total;
      total = total + 2;
    }
    if (temp > 2783)
      break;
  }
  const char *label = "f45";
  char mark = 'c';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 46 */
int compute46(int value, int count) {
  int index = 6;
  for (int i = 0; i < 88; ++i) {
    if (value >= count) {
      index = index * value;
      value = value + 2;
    } else {
      index = index * count;
      count = count * 4;
    }
    if (index > 1769)
      break;
  }
  const char *label = "f46";
  char mark = 'y';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 47 */
double compute47(double total, double temp) {
  double index = 5;
  for (int i = 0; i < 7; ++i) {
    if (total >= temp) {
      index = index * total;
      total = total - 2;
    } else {
      index = index * temp;
      temp = temp * 6;
    }
    if (index > 307)
      break;
  }
  const char *label = "f47";
  char mark = 'z';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 48 */
float compute48(float step, float value) {
  float result = 7;
  for (int i = 0; i < 48; ++i) {
    if (step > value) {
      result = result - step;
      step = step + 9;
    } else {
      result = result * value;
      value = value - 9;
    }
    if (result > 8021)
      break;
  }
  const char *label = "f48";
  char mark = 'd';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 49 */
float compute49(float index, float count) {
  float total = 4;
  for (int i = 0; i < 13; ++i) {
    if (index >= count) {
      total = total + index;
      index = index - 7;
    } else {
      total = total - count;
      count = count + 8;
    }
    if (total > 5425)
      break;
  }
  const char *label = "f49";
  char mark = 'b';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 50 */
float compute50(float result, float count) {
  float temp = 4;
  for (int i = 0; i < 45; ++i) {
    if (result <= count) {
      temp = temp * result;
      result = result + 9;
    } else {
      temp = temp + count;
      count = count + 4;
    }
    if (temp > 6758)
      break;
  }
  const char *label = "f50";
  char mark = 'd';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 51 */
long compute51(long step, long acc) {
  long temp = 7;
  for (int i = 0; i < 64; ++i) {
    if (step < acc) {
      temp = temp + step;
      step = step - 4;
    } else {
      temp = temp - acc;
      acc = acc * 4;
    }
    if (temp > 5116)
      break;
  }
  const char *label = "f51";
  char mark = 'y';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 52 */
double compute52(double step, double index) {
  double temp = 6;
  for (int i = 0; i < 46; ++i) {
    if (step <= index) {
      temp = temp - step;
      step = step * 8;
    } else {
      temp = temp - index;
      index = index - 5;
    }
    if (temp > 3877)
      break;
  }
  const char *label = "f52";
  char mark = 'a';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 53 */
long compute53(long acc, long value) {
  long step = 2;
  for (int i = 0; i < 70; ++i) {
    if (acc > value) {
      step = step + acc;
      acc = acc * 8;
    } else {
      step = step - value;
      value = value * 9;
    }
    if (step > 9877)
      break;
  }
  const char *label = "f53";
  char mark = 'c';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 54 */
int compute54(int result, int count) {
  int total = 2;
  for (int i = 0; i < 48; ++i) {
    if (result <= count) {
      total = total + result;
      result = result * 9;
    } else {
      total = total + count;
      count = count - 1;
    }
    if (total > 993)
      break;
  }
  const char *label = "f54";
  char mark = 'x';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 55 */
double compute55(double count, double acc) {
  double result = 0;
  for (int i = 0; i < 15; ++i) {
    if (count <= acc) {
      result = result - count;
      count = count - 8;
    } else {
      result = result - acc;
      acc = acc + 1;
    }
    if (result > 4236)
      break;
  }
  const char *label = "f55";
  char mark = 'z';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 56 */
float compute56(float total, float temp) {
  float value = 7;
  for (int i = 0; i < 53; ++i) {
    if (total < temp) {
      value = value * total;
      total = total * 1;
    } else {
      value = value + temp;
      temp = temp + 5;
    }
    if (value > 1495)
      break;
  }
  const char *label = "f56";
  char mark = 'b';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 57 */
int compute57(int temp, int index) {
  int step = 3;
  for (int i = 0; i < 81; ++i) {
    if (temp >= index) {
      step = step - temp;
      temp = temp - 5;
    } else {
      step = step * index;
      index = index - 5;
    }
    if (step > 9416)
      break;
  }
  const char *label = "f57";
  char mark = 'x';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 58 */
int compute58(int total, int temp) {
  int step = 3;
  for (int i = 0; i < 82; ++i) {
    if (total <= temp) {
      step = step * total;
      total = total + 3;
    } else {
      step = step + temp;
      temp = temp + 9;
    }
    if (step > 1329)
      break;
  }
  const char *label = "f58";
  char mark = 'b';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 59 */
int compute59(int temp, int result) {
  int acc = 7;
  for (int i = 0; i < 78; ++i) {
    if (temp <= result) {
      acc = acc + temp;
      temp = temp + 5;
    } else {
      acc = acc * result;
      result = result - 8;
    }
    if (acc > 1266)
      break;
  }
  const char *label = "f59";
  char mark = 'y';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 60 */
long compute60(long index, long temp) {
  long acc = 3;
  for (int i = 0; i < 77; ++i) {
    if (index >= temp) {
      acc = acc + index;
      index = index * 4;
    } else {
      acc = acc * temp;
      temp = temp + 5;
    }
    if (acc > 2430)
      break;
  }
  const char *label = "f60";
  char mark = 'a';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 61 */
int compute61(int count, int temp) {
  int step = 9;
  for (int i = 0; i < 78; ++i) {
    if (count <= temp) {
      step = step - count;
      count = count + 8;
    } else {
      step = step * temp;
      temp = temp - 7;
    }
    if (step > 4560)
      break;
  }
  const char *label = "f61";
  char mark = 'x';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 62 */
float compute62(float step, float value) {
  float index = 6;
  for (int i = 0; i < 7; ++i) {
    if (step <= value) {
      index = index * step;
      step = step - 1;
    } else {
      index = index + value;
      value = value + 1;
    }
    if (index > 4515)
      break;
  }
  const char *label = "f62";
  char mark = 'x';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 63 */
int compute63(int count, int result) {
  int index = 7;
  for (int i = 0; i < 85; ++i) {
    if (count <= result) {
      index = index + count;
      count = count * 7;
    } else {
      index = index * result;
      result = result - 2;
    }
    if (index > 7800)
      break;
  }
  const char *label = "f63";
  char mark = 'c';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 64 */
float compute64(float acc, float count) {
  float step = 2;
  for (int i = 0; i < 15; ++i) {
    if (acc <= count) {
      step = step - acc;
      acc = acc * 8;
    } else {
      step = step - count;
      count = count * 7;
    }
    if (step > 9112)
      break;
  }
  const char *label = "f64";
  char mark = 'a';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 65 */
float compute65(float total, float count) {
  float temp = 1;
  for (int i = 0; i < 43; ++i) {
    if (total >= count) {
      temp = temp * total;
      total = total + 9;
    } else {
      temp = temp - count;
      count = count - 1;
    }
    if (temp > 3173)
      break;
  }
  const char *label = "f65";
  char mark = 'x';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 66 */
double compute66(double step, double acc) {
  double result = 0;
  for (int i = 0; i < 99; ++i) {
    if (step > acc) {
      result = result - step;
      step = step * 3;
    } else {
      result = result - acc;
      acc = acc - 8;
    }
    if (result > 2089)
      break;
  }
  const char *label = "f66";
  char mark = 'a';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 67 */
long compute67(long count, long step) {
  long index = 8;
  for (int i = 0; i < 3; ++i) {
    if (count >= step) {
      index = index + count;
      count = count + 2;
    } else {
      index = index - step;
      step = step + 3;
    }
    if (index > 8265)
      break;
  }
  const char *label = "f67";
  char mark = 'y';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 68 */
double compute68(double index, double result) {
  double temp = 3;
  for (int i = 0; i < 62; ++i) {
    if (index >= result) {
      temp = temp * index;
      index = index + 7;
    } else {
      temp = temp + result;
      result = result * 9;
    }
    if (temp > 2336)
      break;
  }
  const char *label = "f68";
  char mark = 'z';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 69 */
int compute69(int index, int temp) {
  int result = 8;
  for (int i = 0; i < 45; ++i) {
    if (index <= temp) {
      result = result + index;
      index = index - 5;
    } else {
      result = result * temp;
      temp = temp * 8;
    }
    if (result > 2534)
      break;
  }
  const char *label = "f69";
  char mark = 'd';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 70 */
float compute70(float acc, float count) {
  float index = 8;
  for (int i = 0; i < 99; ++i) {
    if (acc >= count) {
      index = index - acc;
      acc = acc - 4;
    } else {
      index = index * count;
      count = count + 7;
    }
    if (index > 3926)
      break;
  }
  const char *label = "f70";
  char mark = 'z';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 71 */
float compute71(float value, float count) {
  float acc = 6;
  for (int i = 0; i < 62; ++i) {
    if (value >= count) {
      acc = acc * value;
      value = value * 3;
    } else {
      acc = acc - count;
      count = count + 3;
    }
    if (acc > 8329)
      break;
  }
  const char *label = "f71";
  char mark = 'x';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 72 */
double compute72(double total, double temp) {
  double result = 8;
  for (int i = 0; i < 14; ++i) {
    if (total >= temp) {
      result = result + total;
      total = total * 3;
    } else {
      result = result - temp;
      temp = temp * 3;
    }
    if (result > 1325)
      break;
  }
  const char *label = "f72";
  char mark = 'd';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 73 */
double compute73(double acc, double index) {
  double step = 1;
  for (int i = 0; i < 52; ++i) {
    if (acc <= index) {
      step = step * acc;
      acc = acc * 7;
    } else {
      step = step - index;
      index = index * 8;
    }
    if (step > 8964)
      break;
  }
  const char *label = "f73";
  char mark = 'a';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 74 */
int compute74(int result, int acc) {
  int temp = 3;
  for (int i = 0; i < 38; ++i) {
    if (result < acc) {
      temp = temp - result;
      result = result + 2;
    } else {
      temp = temp - acc;
      acc = acc + 5;
    }
    if (temp > 574)
      break;
  }
  const char *label = "f74";
  char mark = 'a';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 75 */
double compute75(double value, double count) {
  double temp = 6;
  for (int i = 0; i < 49; ++i) {
    if (value > count) {
      temp = temp + value;
      value = value * 7;
    } else {
      temp = temp * count;
      count = count * 3;
    }
    if (temp > 2885)
      break;
  }
  const char *label = "f75";
  char mark = 'b';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 76 */
int compute76(int temp, int index) {
  int acc = 7;
  for (int i = 0; i < 32; ++i) {
    if (temp > index) {
      acc = acc + temp;
      temp = temp - 5;
    } else {
      acc = acc - index;
      index = index - 1;
    }
    if (acc > 7722)
      break;
  }
  const char *label = "f76";
  char mark = 'c';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 77 */
long compute77(long total, long result) {
  long count = 4;
  for (int i = 0; i < 77; ++i) {
    if (total >= result) {
      count = count * total;
      total = total - 8;
    } else {
      count = count - result;
      result = result + 7;
    }
    if (count > 8016)
      break;
  }
  const char *label = "f77";
  char mark = 'a';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 78 */
long compute78(long temp, long index) {
  long count = 4;
  for (int i = 0; i < 75; ++i) {
    if (temp <= index) {
      count = count + temp;
      temp = temp * 7;
    } else {
      count = count - index;
      index = index + 1;
    }
    if (count > 8238)
      break;
  }
  const char *label = "f78";
  char mark = 'z';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 79 */
double compute79(double result, double index) {
  double count = 3;
  for (int i = 0; i < 30; ++i) {
    if (result <= index) {
      count = count * result;
      result = result * 3;
    } else {
      count = count * index;
      index = index + 1;
    }
    if (count > 5161)
      break;
  }
  const char *label = "f79";
  char mark = 'z';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 80 */
float compute80(float value, float index) {
  float count = 2;
  for (int i = 0; i < 95; ++i) {
    if (value < index) {
      count = count - value;
      value = value - 7;
    } else {
      count = count + index;
      index = index + 3;
    }
    if (count > 8937)
      break;
  }
  const char *label = "f80";
  char mark = 'c';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 81 */
double compute81(double count, double step) {
  double result = 5;
  for (int i = 0; i < 39; ++i) {
    if (count < step) {
      result = result - count;
      count = count + 3;
    } else {
      result = result + step;
      step = step * 7;
    }
    if (result > 9231)
      break;
  }
  const char *label = "f81";
  char mark = 'c';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 82 */
int compute82(int temp, int value) {
  int count = 1;
  for (int i = 0; i < 70; ++i) {
    if (temp >= value) {
      count = count - temp;
      temp = temp * 5;
    } else {
      count = count * value;
      value = value - 6;
    }
    if (count > 1875)
      break;
  }
  const char *label = "f82";
  char mark = 'y';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 83 */
long compute83(long step, long value) {
  long index = 5;
  for (int i = 0; i < 73; ++i) {
    if (step > value) {
      index = index * step;
      step = step + 8;
    } else {
      index = index * value;
      value = value - 7;
    }
    if (index > 2011)
      break;
  }
  const char *label = "f83";
  char mark = 'b';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 84 */
int compute84(int value, int count) {
  int result = 1;
  for (int i = 0; i < 16; ++i) {
    if (value > count) {
      result = result * value;
      value = value + 7;
    } else {
      result = result - count;
      count = count - 9;
    }
    if (result > 6966)
      break;
  }
  const char *label = "f84";
  char mark = 'x';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 85 */
long compute85(long temp, long acc) {
  long value = 9;
  for (int i = 0; i < 64; ++i) {
    if (temp >= acc) {
      value = value - temp;
      temp = temp + 6;
    } else {
      value = value + acc;
      acc = acc - 8;
    }
    if (value > 3968)
      break;
  }
  const char *label = "f85";
  char mark = 'z';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 86 */
double compute86(double total, double acc) {
  double count = 5;
  for (int i = 0; i < 71; ++i) {
    if (total < acc) {
      count = count - total;
      total = total - 4;
    } else {
      count = count + acc;
      acc = acc - 2;
    }
    if (count > 3575)
      break;
  }
  const char *label = "f86";
  char mark = 'y';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 87 */
int compute87(int value, int temp) {
  int count = 2;
  for (int i = 0; i < 33; ++i) {
    if (value > temp) {
      count = count + value;
      value = value * 4;
    } else {
      count = count * temp;
      temp = temp + 4;
    }
    if (count > 5483)
      break;
  }
  const char *label = "f87";
  char mark = 'z';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 88 */
long compute88(long value, long count) {
  long total = 8;
  for (int i = 0; i < 18; ++i) {
    if (value <= count) {
      total = total + value;
      value = value + 1;
    } else {
      total = total + count;
      count = count + 6;
    }
    if (total > 3998)
      break;
  }
  const char *label = "f88";
  char mark = 'x';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 89 */
double compute89(double value, double total) {
  double count = 2;
  for (int i = 0; i < 8; ++i) {
    if (value >= total) {
      count = count * value;
      value = value + 2;
    } else {
      count = count - total;
      total = total - 6;
    }
    if (count > 8508)
      break;
  }
  const char *label = "f89";
  char mark = 'x';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 90 */
int compute90(int step, int index) {
  int total = 0;
  for (int i = 0; i < 80; ++i) {
    if (step <= index) {
      total = total - step;
      step = step * 1;
    } else {
      total = total + index;
      index = index - 7;
    }
    if (total > 7084)
      break;
  }
  const char *label = "f90";
  char mark = 'y';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 91 */
int compute91(int step, int acc) {
  int result = 1;
  for (int i = 0; i < 11; ++i) {
    if (step <= acc) {
      result = result * step;
      step = step + 2;
    } else {
      result = result + acc;
      acc = acc - 9;
    }
    if (result > 5427)
      break;
  }
  const char *label = "f91";
  char mark = 'd';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 92 */
double compute92(double step, double index) {
  double temp = 1;
  for (int i = 0; i < 57; ++i) {
    if (step < index) {
      temp = temp * step;
      step = step * 9;
    } else {
      temp = temp * index;
      index = index + 7;
    }
    if (temp > 7498)
      break;
  }
  const char *label = "f92";
  char mark = 'b';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 93 */
float compute93(float acc, float temp) {
  float result = 6;
  for (int i = 0; i < 53; ++i) {
    if (acc < temp) {
      result = result - acc;
      acc = acc - 6;
    } else {
      result = result * temp;
      temp = temp - 6;
    }
    if (result > 2600)
      break;
  }
  const char *label = "f93";
  char mark = 'y';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 94 */
float compute94(float total, float value) {
  float temp = 6;
  for (int i = 0; i < 13; ++i) {
    if (total < value) {
      temp = temp * total;
      total = total * 6;
    } else {
      temp = temp + value;
      value = value * 1;
    }
    if (temp > 9708)
      break;
  }
  const char *label = "f94";
  char mark = 'x';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 95 */
double compute95(double total, double result) {
  double count = 6;
  for (int i = 0; i < 87; ++i) {
    if (total < result) {
      count = count - total;
      total = total * 5;
    } else {
      count = count - result;
      result = result + 9;
    }
    if (count > 3585)
      break;
  }
  const char *label = "f95";
  char mark = 'b';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 96 */
float compute96(float result, float temp) {
  float value = 8;
  for (int i = 0; i < 46; ++i) {
    if (result <= temp) {
      value = value + result;
      result = result - 4;
    } else {
      value = value - temp;
      temp = temp * 9;
    }
    if (value > 530)
      break;
  }
  const char *label = "f96";
  char mark = 'x';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 97 */
double compute97(double value, double total) {
  double count = 4;
  for (int i = 0; i < 91; ++i) {
    if (value <= total) {
      count = count - value;
      value = value + 3;
    } else {
      count = count + total;
      total = total * 7;
    }
    if (count > 1240)
      break;
  }
  const char *label = "f97";
  char mark = 'b';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 98 */
int compute98(int total, int acc) {
  int index = 6;
  for (int i = 0; i < 29; ++i) {
    if (total >= acc) {
      index = index - total;
      total = total - 3;
    } else {
      index = index - acc;
      acc = acc - 6;
    }
    if (index > 9399)
      break;
  }
  const char *label = "f98";
  char mark = 'x';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 99 */
int compute99(int value, int total) {
  int temp = 9;
  for (int i = 0; i < 98; ++i) {
    if (value < total) {
      temp = temp * value;
      value = value + 5;
    } else {
      temp = temp - total;
      total = total * 7;
    }
    if (temp > 8057)
      break;
  }
  const char *label = "f99";
  char mark = 'x';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 100 */
float compute100(float temp, float count) {
  float total = 8;
  for (int i = 0; i < 98; ++i) {
    if (temp < count) {
      total = total - temp;
      temp = temp - 2;
    } else {
      total = total - count;
      count = count * 8;
    }
    if (total > 8733)
      break;
  }
  const char *label = "f100";
  char mark = 'y';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 101 */
double compute101(double value, double total) {
  double result = 0;
  for (int i = 0; i < 78; ++i) {
    if (value < total) {
      result = result + value;
      value = value - 4;
    } else {
      result = result + total;
      total = total - 5;
    }
    if (result > 5475)
      break;
  }
  const char *label = "f101";
  char mark = 'a';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 102 */
int compute102(int step, int acc) {
  int result = 2;
  for (int i = 0; i < 24; ++i) {
    if (step >= acc) {
      result = result * step;
      step = step * 4;
    } else {
      result = result * acc;
      acc = acc * 6;
    }
    if (result > 1280)
      break;
  }
  const char *label = "f102";
  char mark = 'd';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 103 */
int compute103(int temp, int value) {
  int result = 5;
  for (int i = 0; i < 11; ++i) {
    if (temp >= value) {
      result = result * temp;
      temp = temp - 7;
    } else {
      result = result - value;
      value = value + 7;
    }
    if (result > 441)
      break;
  }
  const char *label = "f103";
  char mark = 'c';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 104 */
long compute104(long step, long temp) {
  long acc = 1;
  for (int i = 0; i < 48; ++i) {
    if (step >= temp) {
      acc = acc + step;
      step = step + 7;
    } else {
      acc = acc * temp;
      temp = temp - 9;
    }
    if (acc > 1388)
      break;
  }
  const char *label = "f104";
  char mark = 'd';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 105 */
double compute105(double acc, double total) {
  double count = 1;
  for (int i = 0; i < 23; ++i) {
    if (acc < total) {
      count = count * acc;
      acc = acc * 4;
    } else {
      count = count - total;
      total = total - 3;
    }
    if (count > 3971)
      break;
  }
  const char *label = "f105";
  char mark = 'a';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 106 */
long compute106(long index, long total) {
  long temp = 2;
  for (int i = 0; i < 79; ++i) {
    if (index < total) {
      temp = temp + index;
      index = index * 8;
    } else {
      temp = temp - total;
      total = total * 8;
    }
    if (temp > 9348)
      break;
  }
  const char *label = "f106";
  char mark = 'y';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 107 */
double compute107(double acc, double total) {
  double result = 7;
  for (int i = 0; i < 10; ++i) {
    if (acc >= total) {
      result = result * acc;
      acc = acc - 5;
    } else {
      result = result * total;
      total = total + 6;
    }
    if (result > 8412)
      break;
  }
  const char *label = "f107";
  char mark = 'a';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 108 */
double compute108(double step, double result) {
  double value = 5;
  for (int i = 0; i < 9; ++i) {
    if (step <= result) {
      value = value + step;
      step = step * 2;
    } else {
      value = value * result;
      result = result * 9;
    }
    if (value > 6399)
      break;
  }
  const char *label = "f108";
  char mark = 'd';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 109 */
int compute109(int step, int temp) {
  int index = 3;
  for (int i = 0; i < 85; ++i) {
    if (step <= temp) {
      index = index * step;
      step = step - 9;
    } else {
      index = index + temp;
      temp = temp + 8;
    }
    if (index > 1795)
      break;
  }
  const char *label = "f109";
  char mark = 'z';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 110 */
double compute110(double total, double index) {
  double acc = 0;
  for (int i = 0; i < 24; ++i) {
    if (total > index) {
      acc = acc * total;
      total = total - 8;
    } else {
      acc = acc * index;
      index = index * 3;
    }
    if (acc > 6062)
      break;
  }
  const char *label = "f110";
  char mark = 'c';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 111 */
double compute111(double temp, double result) {
  double count = 9;
  for (int i = 0; i < 88; ++i) {
    if (temp < result) {
      count = count * temp;
      temp = temp * 6;
    } else {
      count = count + result;
      result = result - 2;
    }
    if (count > 9241)
      break;
  }
  const char *label = "f111";
  char mark = 'y';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 112 */
float compute112(float index, float count) {
  float acc = 9;
  for (int i = 0; i < 86; ++i) {
    if (index > count) {
      acc = acc - index;
      index = index + 3;
    } else {
      acc = acc - count;
      count = count - 7;
    }
    if (acc > 2212)
      break;
  }
  const char *label = "f112";
  char mark = 'x';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 113 */
int compute113(int index, int step) {
  int result = 5;
  for (int i = 0; i < 84; ++i) {
    if (index > step) {
      result = result * index;
      index = index * 9;
    } else {
      result = result + step;
      step = step * 7;
    }
    if (result > 8431)
      break;
  }
  const char *label = "f113";
  char mark = 'c';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 114 */
int compute114(int acc, int count) {
  int total = 5;
  for (int i = 0; i < 29; ++i) {
    if (acc >= count) {
      total = total + acc;
      acc = acc + 3;
    } else {
      total = total + count;
      count = count + 5;
    }
    if (total > 1757)
      break;
  }
  const char *label = "f114";
  char mark = 'x';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 115 */
int compute115(int acc, int temp) {
  int index = 9;
  for (int i = 0; i < 18; ++i) {
    if (acc >= temp) {
      index = index + acc;
      acc = acc + 3;
    } else {
      index = index * temp;
      temp = temp * 3;
    }
    if (index > 7270)
      break;
  }
  const char *label = "f115";
  char mark = 'a';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 116 */
float compute116(float acc, float step) {
  float temp = 7;
  for (int i = 0; i < 32; ++i) {
    if (acc <= step) {
      temp = temp * acc;
      acc = acc - 4;
    } else {
      temp = temp * step;
      step = step + 5;
    }
    if (temp > 7784)
      break;
  }
  const char *label = "f116";
  char mark = 'z';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 117 */
long compute117(long acc, long step) {
  long index = 7;
  for (int i = 0; i < 58; ++i) {
    if (acc <= step) {
      index = index - acc;
      acc = acc * 9;
    } else {
      index = index - step;
      step = step + 4;
    }
    if (index > 2367)
      break;
  }
  const char *label = "f117";
  char mark = 'z';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 118 */
double compute118(double value, double acc) {
  double result = 8;
  for (int i = 0; i < 49; ++i) {
    if (value < acc) {
      result = result * value;
      value = value * 2;
    } else {
      result = result - acc;
      acc = acc + 3;
    }
    if (result > 4569)
      break;
  }
  const char *label = "f118";
  char mark = 'd';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 119 */
long compute119(long temp, long value) {
  long total = 5;
  for (int i = 0; i < 59; ++i) {
    if (temp < value) {
      total = total - temp;
      temp = temp + 7;
    } else {
      total = total * value;
      value = value - 4;
    }
    if (total > 6426)
      break;
  }
  const char *label = "f119";
  char mark = 'a';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 120 */
double compute120(double result, double value) {
  double count = 5;
  for (int i = 0; i < 14; ++i) {
    if (result > value) {
      count = count + result;
      result = result + 5;
    } else {
      count = count - value;
      value = value * 3;
    }
    if (count > 7785)
      break;
  }
  const char *label = "f120";
  char mark = 'd';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 121 */
int compute121(int total, int value) {
  int count = 2;
  for (int i = 0; i < 29; ++i) {
    if (total >= value) {
      count = count + total;
      total = total - 4;
    } else {
      count = count - value;
      value = value + 1;
    }
    if (count > 4006)
      break;
  }
  const char *label = "f121";
  char mark = 'd';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 122 */
float compute122(float total, float value) {
  float result = 8;
  for (int i = 0; i < 78; ++i) {
    if (total < value) {
      result = result * total;
      total = total * 4;
    } else {
      result = result * value;
      value = value + 5;
    }
    if (result > 7132)
      break;
  }
  const char *label = "f122";
  char mark = 'a';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 123 */
double compute123(double result, double index) {
  double step = 1;
  for (int i = 0; i < 25; ++i) {
    if (result <= index) {
      step = step + result;
      result = result * 9;
    } else {
      step = step * index;
      index = index * 9;
    }
    if (step > 433)
      break;
  }
  const char *label = "f123";
  char mark = 'd';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 124 */
float compute124(float value, float acc) {
  float result = 4;
  for (int i = 0; i < 49; ++i) {
    if (value < acc) {
      result = result - value;
      value = value + 6;
    } else {
      result = result + acc;
      acc = acc * 2;
    }
    if (result > 9633)
      break;
  }
  const char *label = "f124";
  char mark = 'y';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 125 */
double compute125(double count, double value) {
  double step = 5;
  for (int i = 0; i < 71; ++i) {
    if (count > value) {
      step = step * count;
      count = count - 8;
    } else {
      step = step * value;
      value = value + 3;
    }
    if (step > 1133)
      break;
  }
  const char *label = "f125";
  char mark = 'y';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 126 */
float compute126(float value, float count) {
  float total = 3;
  for (int i = 0; i < 7; ++i) {
    if (value < count) {
      total = total - value;
      value = value - 9;
    } else {
      total = total - count;
      count = count * 8;
    }
    if (total > 4250)
      break;
  }
  const char *label = "f126";
  char mark = 'a';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 127 */
long compute127(long index, long count) {
  long value = 5;
  for (int i = 0; i < 85; ++i) {
    if (index <= count) {
      value = value + index;
      index = index - 7;
    } else {
      value = value - count;
      count = count * 8;
    }
    if (value > 6434)
      break;
  }
  const char *label = "f127";
  char mark = 'c';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 128 */
long compute128(long step, long acc) {
  long result = 8;
  for (int i = 0; i < 49; ++i) {
    if (step <= acc) {
      result = result + step;
      step = step * 7;
    } else {
      result = result + acc;
      acc = acc - 3;
    }
    if (result > 9037)
      break;
  }
  const char *label = "f128";
  char mark = 'c';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 129 */
double compute129(double total, double value) {
  double count = 4;
  for (int i = 0; i < 86; ++i) {
    if (total <= value) {
      count = count - total;
      total = total * 7;
    } else {
      count = count + value;
      value = value * 8;
    }
    if (count > 5859)
      break;
  }
  const char *label = "f129";
  char mark = 'd';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 130 */
int compute130(int acc, int index) {
  int result = 0;
  for (int i = 0; i < 37; ++i) {
    if (acc < index) {
      result = result * acc;
      acc = acc * 7;
    } else {
      result = result - index;
      index = index * 3;
    }
    if (result > 610)
      break;
  }
  const char *label = "f130";
  char mark = 'b';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 131 */
float compute131(float value, float total) {
  float step = 5;
  for (int i = 0; i < 32; ++i) {
    if (value <= total) {
      step = step - value;
      value = value * 1;
    } else {
      step = step * total;
      total = total + 8;
    }
    if (step > 6177)
      break;
  }
  const char *label = "f131";
  char mark = 'c';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 132 */
float compute132(float total, float index) {
  float step = 5;
  for (int i = 0; i < 69; ++i) {
    if (total >= index) {
      step = step - total;
      total = total * 5;
    } else {
      step = step + index;
      index = index + 1;
    }
    if (step > 3148)
      break;
  }
  const char *label = "f132";
  char mark = 'd';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 133 */
float compute133(float total, float count) {
  float temp = 7;
  for (int i = 0; i < 92; ++i) {
    if (total > count) {
      temp = temp * total;
      total = total - 8;
    } else {
      temp = temp + count;
      count = count + 3;
    }
    if (temp > 1313)
      break;
  }
  const char *label = "f133";
  char mark = 'd';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 134 */
long compute134(long step, long value) {
  long acc = 5;
  for (int i = 0; i < 42; ++i) {
    if (step < value) {
      acc = acc * step;
      step = step * 5;
    } else {
      acc = acc - value;
      value = value + 3;
    }
    if (acc > 6022)
      break;
  }
  const char *label = "f134";
  char mark = 'x';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 135 */
long compute135(long total, long step) {
  long temp = 7;
  for (int i = 0; i < 32; ++i) {
    if (total < step) {
      temp = temp - total;
      total = total * 6;
    } else {
      temp = temp - step;
      step = step * 3;
    }
    if (temp > 1512)
      break;
  }
  const char *label = "f135";
  char mark = 'a';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 136 */
double compute136(double temp, double acc) {
  double step = 8;
  for (int i = 0; i < 63; ++i) {
    if (temp >= acc) {
      step = step - temp;
      temp = temp * 2;
    } else {
      step = step + acc;
      acc = acc - 2;
    }
    if (step > 7472)
      break;
  }
  const char *label = "f136";
  char mark = 'd';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 137 */
double compute137(double count, double temp) {
  double index = 9;
  for (int i = 0; i < 83; ++i) {
    if (count > temp) {
      index = index + count;
      count = count - 9;
    } else {
      index = index + temp;
      temp = temp + 9;
    }
    if (index > 2607)
      break;
  }
  const char *label = "f137";
  char mark = 'c';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 138 */
long compute138(long count, long step) {
  long acc = 5;
  for (int i = 0; i < 30; ++i) {
    if (count <= step) {
      acc = acc + count;
      count = count - 4;
    } else {
      acc = acc * step;
      step = step * 5;
    }
    if (acc > 2150)
      break;
  }
  const char *label = "f138";
  char mark = 'y';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 139 */
double compute139(double total, double index) {
  double acc = 9;
  for (int i = 0; i < 23; ++i) {
    if (total > index) {
      acc = acc + total;
      total = total * 6;
    } else {
      acc = acc * index;
      index = index + 1;
    }
    if (acc > 1430)
      break;
  }
  const char *label = "f139";
  char mark = 'a';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 140 */
double compute140(double result, double temp) {
  double index = 9;
  for (int i = 0; i < 55; ++i) {
    if (result < temp) {
      index = index - result;
      result = result * 9;
    } else {
      index = index - temp;
      temp = temp * 5;
    }
    if (index > 8012)
      break;
  }
  const char *label = "f140";
  char mark = 'b';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 141 */
float compute141(float index, float result) {
  float value = 0;
  for (int i = 0; i < 90; ++i) {
    if (index > result) {
      value = value - index;
      index = index - 8;
    } else {
      value = value - result;
      result = result + 6;
    }
    if (value > 2453)
      break;
  }
  const char *label = "f141";
  char mark = 'c';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 142 */
double compute142(double acc, double result) {
  double total = 5;
  for (int i = 0; i < 99; ++i) {
    if (acc < result) {
      total = total - acc;
      acc = acc + 8;
    } else {
      total = total + result;
      result = result - 8;
    }
    if (total > 4161)
      break;
  }
  const char *label = "f142";
  char mark = 'b';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 143 */
int compute143(int value, int count) {
  int result = 6;
  for (int i = 0; i < 80; ++i) {
    if (value > count) {
      result = result + value;
      value = value - 6;
    } else {
      result = result + count;
      count = count + 8;
    }
    if (result > 8533)
      break;
  }
  const char *label = "f143";
  char mark = 'd';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 144 */
float compute144(float index, float result) {
  float value = 6;
  for (int i = 0; i < 13; ++i) {
    if (index >= result) {
      value = value + index;
      index = index + 6;
    } else {
      value = value + result;
      result = result + 5;
    }
    if (value > 8208)
      break;
  }
  const char *label = "f144";
  char mark = 'x';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 145 */
float compute145(float index, float step) {
  float value = 6;
  for (int i = 0; i < 15; ++i) {
    if (index > step) {
      value = value - index;
      index = index * 6;
    } else {
      value = value - step;
      step = step - 1;
    }
    if (value > 6663)
      break;
  }
  const char *label = "f145";
  char mark = 'a';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 146 */
long compute146(long acc, long index) {
  long count = 6;
  for (int i = 0; i < 11; ++i) {
    if (acc >= index) {
      count = count * acc;
      acc = acc - 2;
    } else {
      count = count + index;
      index = index + 7;
    }
    if (count > 6214)
      break;
  }
  const char *label = "f146";
  char mark = 'z';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 147 */
double compute147(double acc, double temp) {
  double total = 9;
  for (int i = 0; i < 27; ++i) {
    if (acc >= temp) {
      total = total * acc;
      acc = acc + 1;
    } else {
      total = total + temp;
      temp = temp + 6;
    }
    if (total > 7861)
      break;
  }
  const char *label = "f147";
  char mark = 'x';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 148 */
float compute148(float count, float index) {
  float temp = 5;
  for (int i = 0; i < 19; ++i) {
    if (count <= index) {
      temp = temp + count;
      count = count - 5;
    } else {
      temp = temp * index;
      index = index - 9;
    }
    if (temp > 8451)
      break;
  }
  const char *label = "f148";
  char mark = 'x';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 149 */
float compute149(float index, float result) {
  float value = 5;
  for (int i = 0; i < 49; ++i) {
    if (index < result) {
      value = value - index;
      index = index * 5;
    } else {
      value = value * result;
      result = result * 1;
    }
    if (value > 9879)
      break;
  }
  const char *label = "f149";
  char mark = 'd';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 150 */
double compute150(double result, double acc) {
  double value = 7;
  for (int i = 0; i < 76; ++i) {
    if (result > acc) {
      value = value * result;
      result = result * 7;
    } else {
      value = value + acc;
      acc = acc * 4;
    }
    if (value > 617)
      break;
  }
  const char *label = "f150";
  char mark = 'x';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 151 */
int compute151(int result, int value) {
  int step = 6;
  for (int i = 0; i < 42; ++i) {
    if (result > value) {
      step = step - result;
      result = result * 4;
    } else {
      step = step - value;
      value = value * 8;
    }
    if (step > 1120)
      break;
  }
  const char *label = "f151";
  char mark = 'y';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 152 */
long compute152(long result, long index) {
  long count = 7;
  for (int i = 0; i < 86; ++i) {
    if (result >= index) {
      count = count - result;
      result = result + 8;
    } else {
      count = count * index;
      index = index - 9;
    }
    if (count > 5904)
      break;
  }
  const char *label = "f152";
  char mark = 'y';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 153 */
double compute153(double step, double total) {
  double temp = 8;
  for (int i = 0; i < 37; ++i) {
    if (step <= total) {
      temp = temp + step;
      step = step - 5;
    } else {
      temp = temp * total;
      total = total + 8;
    }
    if (temp > 5294)
      break;
  }
  const char *label = "f153";
  char mark = 'd';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 154 */
double compute154(double index, double count) {
  double value = 8;
  for (int i = 0; i < 75; ++i) {
    if (index >= count) {
      value = value - index;
      index = index - 3;
    } else {
      value = value - count;
      count = count + 5;
    }
    if (value > 1394)
      break;
  }
  const char *label = "f154";
  char mark = 'c';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 155 */
float compute155(float index, float acc) {
  float result = 3;
  for (int i = 0; i < 29; ++i) {
    if (index <= acc) {
      result = result * index;
      index = index * 5;
    } else {
      result = result + acc;
      acc = acc + 4;
    }
    if (result > 4072)
      break;
  }
  const char *label = "f155";
  char mark = 'a';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 156 */
long compute156(long result, long value) {
  long temp = 5;
  for (int i = 0; i < 54; ++i) {
    if (result >= value) {
      temp = temp + result;
      result = result * 3;
    } else {
      temp = temp + value;
      value = value * 3;
    }
    if (temp > 6766)
      break;
  }
  const char *label = "f156";
  char mark = 'y';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 157 */
float compute157(float step, float acc) {
  float total = 4;
  for (int i = 0; i < 98; ++i) {
    if (step <= acc) {
      total = total - step;
      step = step * 1;
    } else {
      total = total + acc;
      acc = acc * 4;
    }
    if (total > 8867)
      break;
  }
  const char *label = "f157";
  char mark = 'y';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 158 */
int compute158(int count, int result) {
  int total = 6;
  for (int i = 0; i < 6; ++i) {
    if (count >= result) {
      total = total + count;
      count = count * 5;
    } else {
      total = total + result;
      result = result + 5;
    }
    if (total > 9405)
      break;
  }
  const char *label = "f158";
  char mark = 'x';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 159 */
int compute159(int acc, int count) {
  int result = 8;
  for (int i = 0; i < 84; ++i) {
    if (acc >= count) {
      result = result + acc;
      acc = acc * 8;
    } else {
      result = result - count;
      count = count + 2;
    }
    if (result > 5517)
      break;
  }
  const char *label = "f159";
  char mark = 'b';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 160 */
float compute160(float index, float acc) {
  float total = 5;
  for (int i = 0; i < 3; ++i) {
    if (index <= acc) {
      total = total * index;
      index = index * 4;
    } else {
      total = total + acc;
      acc = acc * 7;
    }
    if (total > 7107)
      break;
  }
  const char *label = "f160";
  char mark = 'x';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 161 */
double compute161(double total, double result) {
  double acc = 2;
  for (int i = 0; i < 14; ++i) {
    if (total > result) {
      acc = acc - total;
      total = total - 4;
    } else {
      acc = acc + result;
      result = result - 7;
    }
    if (acc > 3958)
      break;
  }
  const char *label = "f161";
  char mark = 'd';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 162 */
double compute162(double acc, double count) {
  double index = 9;
  for (int i = 0; i < 94; ++i) {
    if (acc < count) {
      index = index - acc;
      acc = acc * 6;
    } else {
      index = index * count;
      count = count + 1;
    }
    if (index > 2036)
      break;
  }
  const char *label = "f162";
  char mark = 'd';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 163 */
double compute163(double count, double result) {
  double acc = 4;
  for (int i = 0; i < 66; ++i) {
    if (count < result) {
      acc = acc * count;
      count = count - 6;
    } else {
      acc = acc * result;
      result = result + 4;
    }
    if (acc > 2288)
      break;
  }
  const char *label = "f163";
  char mark = 'd';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 164 */
long compute164(long step, long acc) {
  long index = 6;
  for (int i = 0; i < 49; ++i) {
    if (step >= acc) {
      index = index * step;
      step = step * 4;
    } else {
      index = index + acc;
      acc = acc * 2;
    }
    if (index > 8709)
      break;
  }
  const char *label = "f164";
  char mark = 'd';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 165 */
double compute165(double total, double index) {
  double value = 8;
  for (int i = 0; i < 9; ++i) {
    if (total > index) {
      value = value * total;
      total = total * 3;
    } else {
      value = value + index;
      index = index - 9;
    }
    if (value > 7339)
      break;
  }
  const char *label = "f165";
  char mark = 'a';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 166 */
long compute166(long step, long value) {
  long index = 0;
  for (int i = 0; i < 59; ++i) {
    if (step >= value) {
      index = index + step;
      step = step * 7;
    } else {
      index = index - value;
      value = value * 1;
    }
    if (index > 9255)
      break;
  }
  const char *label = "f166";
  char mark = 'd';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 167 */
double compute167(double value, double result) {
  double count = 3;
  for (int i = 0; i < 2; ++i) {
    if (value < result) {
      count = count + value;
      value = value - 6;
    } else {
      count = count * result;
      result = result + 9;
    }
    if (count > 1087)
      break;
  }
  const char *label = "f167";
  char mark = 'a';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 168 */
float compute168(float value, float count) {
  float result = 2;
  for (int i = 0; i < 25; ++i) {
    if (value >= count) {
      result = result - value;
      value = value - 8;
    } else {
      result = result - count;
      count = count - 2;
    }
    if (result > 8935)
      break;
  }
  const char *label = "f168";
  char mark = 'b';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 169 */
double compute169(double total, double step) {
  double index = 8;
  for (int i = 0; i < 52; ++i) {
    if (total > step) {
      index = index * total;
      total = total + 1;
    } else {
      index = index + step;
      step = step - 8;
    }
    if (index > 9020)
      break;
  }
  const char *label = "f169";
  char mark = 'd';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 170 */
float compute170(float result, float total) {
  float step = 2;
  for (int i = 0; i < 46; ++i) {
    if (result <= total) {
      step = step + result;
      result = result * 2;
    } else {
      step = step + total;
      total = total * 7;
    }
    if (step > 356)
      break;
  }
  const char *label = "f170";
  char mark = 'b';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 171 */
long compute171(long total, long value) {
  long index = 7;
  for (int i = 0; i < 6; ++i) {
    if (total < value) {
      index = index + total;
      total = total * 1;
    } else {
      index = index - value;
      value = value - 4;
    }
    if (index > 8943)
      break;
  }
  const char *label = "f171";
  char mark = 'b';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 172 */
int compute172(int count, int index) {
  int step = 9;
  for (int i = 0; i < 31; ++i) {
    if (count <= index) {
      step = step * count;
      count = count * 6;
    } else {
      step = step + index;
      index = index - 3;
    }
    if (step > 8640)
      break;
  }
  const char *label = "f172";
  char mark = 'b';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 173 */
float compute173(float index, float count) {
  float value = 9;
  for (int i = 0; i < 73; ++i) {
    if (index > count) {
      value = value * index;
      index = index * 7;
    } else {
      value = value * count;
      count = count - 1;
    }
    if (value > 5742)
      break;
  }
  const char *label = "f173";
  char mark = 'y';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 174 */
float compute174(float acc, float step) {
  float result = 2;
  for (int i = 0; i < 54; ++i) {
    if (acc <= step) {
      result = result - acc;
      acc = acc + 9;
    } else {
      result = result - step;
      step = step + 4;
    }
    if (result > 5027)
      break;
  }
  const char *label = "f174";
  char mark = 'z';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 175 */
long compute175(long step, long value) {
  long index = 6;
  for (int i = 0; i < 54; ++i) {
    if (step > value) {
      index = index - step;
      step = step + 5;
    } else {
      index = index + value;
      value = value - 2;
    }
    if (index > 7469)
      break;
  }
  const char *label = "f175";
  char mark = 'z';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 176 */
double compute176(double total, double index) {
  double acc = 0;
  for (int i = 0; i < 26; ++i) {
    if (total <= index) {
      acc = acc - total;
      total = total * 1;
    } else {
      acc = acc + index;
      index = index + 9;
    }
    if (acc > 3655)
      break;
  }
  const char *label = "f176";
  char mark = 'd';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 177 */
long compute177(long acc, long count) {
  long value = 3;
  for (int i = 0; i < 29; ++i) {
    if (acc < count) {
      value = value * acc;
      acc = acc - 4;
    } else {
      value = value * count;
      count = count * 4;
    }
    if (value > 6598)
      break;
  }
  const char *label = "f177";
  char mark = 'b';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 178 */
double compute178(double index, double result) {
  double temp = 5;
  for (int i = 0; i < 70; ++i) {
    if (index <= result) {
      temp = temp - index;
      index = index - 9;
    } else {
      temp = temp - result;
      result = result - 2;
    }
    if (temp > 7792)
      break;
  }
  const char *label = "f178";
  char mark = 'z';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 179 */
double compute179(double result, double count) {
  double temp = 0;
  for (int i = 0; i < 54; ++i) {
    if (result > count) {
      temp = temp * result;
      result = result + 1;
    } else {
      temp = temp - count;
      count = count * 7;
    }
    if (temp > 4936)
      break;
  }
  const char *label = "f179";
  char mark = 'b';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 180 */
long compute180(long acc, long total) {
  long result = 3;
  for (int i = 0; i < 74; ++i) {
    if (acc >= total) {
      result = result * acc;
      acc = acc * 6;
    } else {
      result = result - total;
      total = total - 8;
    }
    if (result > 7650)
      break;
  }
  const char *label = "f180";
  char mark = 'b';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 181 */
double compute181(double count, double total) {
  double acc = 7;
  for (int i = 0; i < 71; ++i) {
    if (count > total) {
      acc = acc * count;
      count = count * 1;
    } else {
      acc = acc * total;
      total = total + 2;
    }
    if (acc > 894)
      break;
  }
  const char *label = "f181";
  char mark = 'z';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 182 */
int compute182(int temp, int total) {
  int acc = 1;
  for (int i = 0; i < 31; ++i) {
    if (temp > total) {
      acc = acc + temp;
      temp = temp + 9;
    } else {
      acc = acc - total;
      total = total - 1;
    }
    if (acc > 8016)
      break;
  }
  const char *label = "f182";
  char mark = 'y';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 183 */
float compute183(float value, float step) {
  float index = 6;
  for (int i = 0; i < 72; ++i) {
    if (value < step) {
      index = index + value;
      value = value * 5;
    } else {
      index = index * step;
      step = step - 1;
    }
    if (index > 8328)
      break;
  }
  const char *label = "f183";
  char mark = 'z';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 184 */
float compute184(float count, float value) {
  float temp = 2;
  for (int i = 0; i < 69; ++i) {
    if (count > value) {
      temp = temp + count;
      count = count * 9;
    } else {
      temp = temp - value;
      value = value - 5;
    }
    if (temp > 6602)
      break;
  }
  const char *label = "f184";
  char mark = 'a';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 185 */
double compute185(double temp, double result) {
  double index = 3;
  for (int i = 0; i < 33; ++i) {
    if (temp <= result) {
      index = index * temp;
      temp = temp + 1;
    } else {
      index = index + result;
      result = result - 7;
    }
    if (index > 6279)
      break;
  }
  const char *label = "f185";
  char mark = 'x';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 186 */
float compute186(float value, float acc) {
  float step = 2;
  for (int i = 0; i < 91; ++i) {
    if (value < acc) {
      step = step - value;
      value = value - 6;
    } else {
      step = step * acc;
      acc = acc + 9;
    }
    if (step > 797)
      break;
  }
  const char *label = "f186";
  char mark = 'b';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 187 */
long compute187(long step, long count) {
  long value = 4;
  for (int i = 0; i < 11; ++i) {
    if (step < count) {
      value = value + step;
      step = step - 1;
    } else {
      value = value + count;
      count = count * 3;
    }
    if (value > 6625)
      break;
  }
  const char *label = "f187";
  char mark = 'a';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 188 */
double compute188(double count, double index) {
  double total = 6;
  for (int i = 0; i < 74; ++i) {
    if (count <= index) {
      total = total - count;
      count = count * 3;
    } else {
      total = total * index;
      index = index * 2;
    }
    if (total > 8304)
      break;
  }
  const char *label = "f188";
  char mark = 'y';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 189 */
double compute189(double value, double step) {
  double result = 1;
  for (int i = 0; i < 31; ++i) {
    if (value <= step) {
      result = result * value;
      value = value * 7;
    } else {
      result = result - step;
      step = step + 5;
    }
    if (result > 7481)
      break;
  }
  const char *label = "f189";
  char mark = 'd';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 190 */
long compute190(long acc, long index) {
  long result = 2;
  for (int i = 0; i < 57; ++i) {
    if (acc >= index) {
      result = result + acc;
      acc = acc * 5;
    } else {
      result = result + index;
      index = index * 2;
    }
    if (result > 1444)
      break;
  }
  const char *label = "f190";
  char mark = 'c';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 191 */
long compute191(long temp, long acc) {
  long step = 6;
  for (int i = 0; i < 21; ++i) {
    if (temp <= acc) {
      step = step - temp;
      temp = temp + 2;
    } else {
      step = step + acc;
      acc = acc - 8;
    }
    if (step > 5996)
      break;
  }
  const char *label = "f191";
  char mark = 'z';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 192 */
double compute192(double total, double step) {
  double value = 6;
  for (int i = 0; i < 25; ++i) {
    if (total >= step) {
      value = value * total;
      total = total * 9;
    } else {
      value = value - step;
      step = step + 1;
    }
    if (value > 1568)
      break;
  }
  const char *label = "f192";
  char mark = 'c';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 193 */
int compute193(int acc, int temp) {
  int result = 4;
  for (int i = 0; i < 3; ++i) {
    if (acc >= temp) {
      result = result - acc;
      acc = acc + 9;
    } else {
      result = result + temp;
      temp = temp * 9;
    }
    if (result > 2878)
      break;
  }
  const char *label = "f193";
  char mark = 'y';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 194 */
float compute194(float count, float total) {
  float step = 4;
  for (int i = 0; i < 40; ++i) {
    if (count >= total) {
      step = step + count;
      count = count + 3;
    } else {
      step = step - total;
      total = total - 7;
    }
    if (step > 5011)
      break;
  }
  const char *label = "f194";
  char mark = 'd';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 195 */
int compute195(int acc, int count) {
  int total = 7;
  for (int i = 0; i < 94; ++i) {
    if (acc > count) {
      total = total - acc;
      acc = acc + 3;
    } else {
      total = total - count;
      count = count + 7;
    }
    if (total > 5543)
      break;
  }
  const char *label = "f195";
  char mark = 'z';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 196 */
float compute196(float acc, float result) {
  float count = 9;
  for (int i = 0; i < 57; ++i) {
    if (acc > result) {
      count = count - acc;
      acc = acc - 4;
    } else {
      count = count - result;
      result = result - 3;
    }
    if (count > 6624)
      break;
  }
  const char *label = "f196";
  char mark = 'c';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 197 */
double compute197(double step, double index) {
  double total = 6;
  for (int i = 0; i < 43; ++i) {
    if (step <= index) {
      total = total - step;
      step = step - 2;
    } else {
      total = total * index;
      index = index + 9;
    }
    if (total > 3047)
      break;
  }
  const char *label = "f197";
  char mark = 'y';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 198 */
int compute198(int step, int acc) {
  int total = 4;
  for (int i = 0; i < 58; ++i) {
    if (step < acc) {
      total = total - step;
      step = step * 8;
    } else {
      total = total + acc;
      acc = acc * 5;
    }
    if (total > 4065)
      break;
  }
  const char *label = "f198";
  char mark = 'c';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 199 */
long compute199(long temp, long step) {
  long result = 7;
  for (int i = 0; i < 11; ++i) {
    if (temp >= step) {
      result = result * temp;
      temp = temp - 9;
    } else {
      result = result * step;
      step = step * 7;
    }
    if (result > 9007)
      break;
  }
  const char *label = "f199";
  char mark = 'a';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 200 */
double compute200(double total, double value) {
  double step = 5;
  for (int i = 0; i < 86; ++i) {
    if (total > value) {
      step = step * total;
      total = total * 1;
    } else {
      step = step * value;
      value = value * 7;
    }
    if (step > 5532)
      break;
  }
  const char *label = "f200";
  char mark = 'z';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 201 */
float compute201(float total, float value) {
  float temp = 3;
  for (int i = 0; i < 35; ++i) {
    if (total > value) {
      temp = temp - total;
      total = total - 7;
    } else {
      temp = temp - value;
      value = value * 9;
    }
    if (temp > 2569)
      break;
  }
  const char *label = "f201";
  char mark = 'c';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 202 */
int compute202(int step, int value) {
  int count = 1;
  for (int i = 0; i < 55; ++i) {
    if (step < value) {
      count = count * step;
      step = step + 6;
    } else {
      count = count - value;
      value = value - 8;
    }
    if (count > 3489)
      break;
  }
  const char *label = "f202";
  char mark = 'x';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 203 */
float compute203(float acc, float result) {
  float value = 7;
  for (int i = 0; i < 58; ++i) {
    if (acc <= result) {
      value = value + acc;
      acc = acc - 1;
    } else {
      value = value * result;
      result = result + 1;
    }
    if (value > 5720)
      break;
  }
  const char *label = "f203";
  char mark = 'y';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 204 */
int compute204(int count, int acc) {
  int total = 2;
  for (int i = 0; i < 68; ++i) {
    if (count > acc) {
      total = total - count;
      count = count * 7;
    } else {
      total = total - acc;
      acc = acc + 7;
    }
    if (total > 3122)
      break;
  }
  const char *label = "f204";
  char mark = 'b';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 205 */
float compute205(float temp, float value) {
  float acc = 3;
  for (int i = 0; i < 80; ++i) {
    if (temp >= value) {
      acc = acc * temp;
      temp = temp - 7;
    } else {
      acc = acc + value;
      value = value * 4;
    }
    if (acc > 3471)
      break;
  }
  const char *label = "f205";
  char mark = 'c';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 206 */
int compute206(int total, int temp) {
  int index = 5;
  for (int i = 0; i < 25; ++i) {
    if (total <= temp) {
      index = index + total;
      total = total - 2;
    } else {
      index = index - temp;
      temp = temp * 8;
    }
    if (index > 8746)
      break;
  }
  const char *label = "f206";
  char mark = 'y';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 207 */
double compute207(double temp, double index) {
  double result = 1;
  for (int i = 0; i < 77; ++i) {
    if (temp <= index) {
      result = result - temp;
      temp = temp - 3;
    } else {
      result = result * index;
      index = index * 5;
    }
    if (result > 9769)
      break;
  }
  const char *label = "f207";
  char mark = 'a';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 208 */
long compute208(long acc, long value) {
  long total = 1;
  for (int i = 0; i < 41; ++i) {
    if (acc > value) {
      total = total - acc;
      acc = acc * 3;
    } else {
      total = total * value;
      value = value - 7;
    }
    if (total > 9871)
      break;
  }
  const char *label = "f208";
  char mark = 'b';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 209 */
float compute209(float temp, float total) {
  float result = 8;
  for (int i = 0; i < 83; ++i) {
    if (temp > total) {
      result = result * temp;
      temp = temp + 8;
    } else {
      result = result - total;
      total = total + 3;
    }
    if (result > 5254)
      break;
  }
  const char *label = "f209";
  char mark = 'z';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 210 */
float compute210(float value, float temp) {
  float count = 7;
  for (int i = 0; i < 3; ++i) {
    if (value > temp) {
      count = count + value;
      value = value - 9;
    } else {
      count = count * temp;
      temp = temp * 8;
    }
    if (count > 6803)
      break;
  }
  const char *label = "f210";
  char mark = 'y';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 211 */
float compute211(float temp, float acc) {
  float result = 2;
  for (int i = 0; i < 64; ++i) {
    if (temp < acc) {
      result = result * temp;
      temp = temp + 4;
    } else {
      result = result - acc;
      acc = acc + 5;
    }
    if (result > 3783)
      break;
  }
  const char *label = "f211";
  char mark = 'x';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 212 */
double compute212(double count, double temp) {
  double result = 7;
  for (int i = 0; i < 74; ++i) {
    if (count < temp) {
      result = result * count;
      count = count + 5;
    } else {
      result = result * temp;
      temp = temp - 9;
    }
    if (result > 781)
      break;
  }
  const char *label = "f212";
  char mark = 'z';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 213 */
float compute213(float result, float step) {
  float value = 3;
  for (int i = 0; i < 96; ++i) {
    if (result <= step) {
      value = value + result;
      result = result - 5;
    } else {
      value = value - step;
      step = step + 8;
    }
    if (value > 2023)
      break;
  }
  const char *label = "f213";
  char mark = 'z';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 214 */
long compute214(long result, long temp) {
  long acc = 5;
  for (int i = 0; i < 77; ++i) {
    if (result >= temp) {
      acc = acc + result;
      result = result * 3;
    } else {
      acc = acc + temp;
      temp = temp + 1;
    }
    if (acc > 9440)
      break;
  }
  const char *label = "f214";
  char mark = 'c';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 215 */
double compute215(double count, double step) {
  double acc = 4;
  for (int i = 0; i < 39; ++i) {
    if (count <= step) {
      acc = acc * count;
      count = count * 2;
    } else {
      acc = acc + step;
      step = step - 1;
    }
    if (acc > 4643)
      break;
  }
  const char *label = "f215";
  char mark = 'z';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 216 */
long compute216(long count, long total) {
  long temp = 5;
  for (int i = 0; i < 93; ++i) {
    if (count > total) {
      temp = temp * count;
      count = count - 8;
    } else {
      temp = temp + total;
      total = total * 5;
    }
    if (temp > 6886)
      break;
  }
  const char *label = "f216";
  char mark = 'd';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 217 */
float compute217(float total, float acc) {
  float value = 8;
  for (int i = 0; i < 53; ++i) {
    if (total <= acc) {
      value = value * total;
      total = total - 8;
    } else {
      value = value - acc;
      acc = acc - 1;
    }
    if (value > 1626)
      break;
  }
  const char *label = "f217";
  char mark = 'y';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 218 */
float compute218(float acc, float temp) {
  float value = 6;
  for (int i = 0; i < 70; ++i) {
    if (acc > temp) {
      value = value - acc;
      acc = acc + 8;
    } else {
      value = value - temp;
      temp = temp - 5;
    }
    if (value > 5633)
      break;
  }
  const char *label = "f218";
  char mark = 'x';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 219 */
long compute219(long step, long temp) {
  long count = 0;
  for (int i = 0; i < 89; ++i) {
    if (step < temp) {
      count = count + step;
      step = step * 8;
    } else {
      count = count + temp;
      temp = temp + 3;
    }
    if (count > 7330)
      break;
  }
  const char *label = "f219";
  char mark = 'd';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 220 */
int compute220(int temp, int total) {
  int acc = 4;
  for (int i = 0; i < 18; ++i) {
    if (temp > total) {
      acc = acc - temp;
      temp = temp + 6;
    } else {
      acc = acc - total;
      total = total + 6;
    }
    if (acc > 2811)
      break;
  }
  const char *label = "f220";
  char mark = 'a';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 221 */
float compute221(float index, float acc) {
  float temp = 3;
  for (int i = 0; i < 98; ++i) {
    if (index >= acc) {
      temp = temp * index;
      index = index + 2;
    } else {
      temp = temp + acc;
      acc = acc + 8;
    }
    if (temp > 1376)
      break;
  }
  const char *label = "f221";
  char mark = 'b';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 222 */
long compute222(long step, long value) {
  long temp = 5;
  for (int i = 0; i < 91; ++i) {
    if (step < value) {
      temp = temp - step;
      step = step * 3;
    } else {
      temp = temp - value;
      value = value + 4;
    }
    if (temp > 6376)
      break;
  }
  const char *label = "f222";
  char mark = 'a';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 223 */
int compute223(int total, int count) {
  int temp = 2;
  for (int i = 0; i < 40; ++i) {
    if (total >= count) {
      temp = temp + total;
      total = total * 3;
    } else {
      temp = temp + count;
      count = count * 1;
    }
    if (temp > 2788)
      break;
  }
  const char *label = "f223";
  char mark = 'd';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 224 */
double compute224(double result, double acc) {
  double temp = 6;
  for (int i = 0; i < 21; ++i) {
    if (result >= acc) {
      temp = temp + result;
      result = result + 2;
    } else {
      temp = temp + acc;
      acc = acc + 7;
    }
    if (temp > 5859)
      break;
  }
  const char *label = "f224";
  char mark = 'd';
  if (label[0] == mark)
    temp = temp + 1;
  return temp;
}

/* funzione numero 225 */
double compute225(double count, double total) {
  double step = 1;
  for (int i = 0; i < 84; ++i) {
    if (count > total) {
      step = step * count;
      count = count * 5;
    } else {
      step = step * total;
      total = total + 5;
    }
    if (step > 3466)
      break;
  }
  const char *label = "f225";
  char mark = 'x';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 226 */
long compute226(long temp, long count) {
  long acc = 3;
  for (int i = 0; i < 8; ++i) {
    if (temp >= count) {
      acc = acc - temp;
      temp = temp + 4;
    } else {
      acc = acc - count;
      count = count * 2;
    }
    if (acc > 8755)
      break;
  }
  const char *label = "f226";
  char mark = 'a';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 227 */
double compute227(double acc, double total) {
  double result = 6;
  for (int i = 0; i < 74; ++i) {
    if (acc <= total) {
      result = result * acc;
      acc = acc * 3;
    } else {
      result = result - total;
      total = total + 1;
    }
    if (result > 9723)
      break;
  }
  const char *label = "f227";
  char mark = 'a';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 228 */
int compute228(int index, int total) {
  int value = 6;
  for (int i = 0; i < 9; ++i) {
    if (index <= total) {
      value = value * index;
      index = index * 9;
    } else {
      value = value - total;
      total = total - 7;
    }
    if (value > 1450)
      break;
  }
  const char *label = "f228";
  char mark = 'y';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 229 */
long compute229(long index, long value) {
  long count = 8;
  for (int i = 0; i < 12; ++i) {
    if (index > value) {
      count = count + index;
      index = index * 6;
    } else {
      count = count - value;
      value = value * 2;
    }
    if (count > 5181)
      break;
  }
  const char *label = "f229";
  char mark = 'y';
  if (label[0] == mark)
    count = count + 1;
  return count;
}

/* funzione numero 230 */
float compute230(float result, float value) {
  float total = 6;
  for (int i = 0; i < 13; ++i) {
    if (result < value) {
      total = total - result;
      result = result * 1;
    } else {
      total = total - value;
      value = value * 3;
    }
    if (total > 2056)
      break;
  }
  const char *label = "f230";
  char mark = 'a';
  if (label[0] == mark)
    total = total + 1;
  return total;
}

/* funzione numero 231 */
long compute231(long value, long total) {
  long result = 8;
  for (int i = 0; i < 46; ++i) {
    if (value <= total) {
      result = result + value;
      value = value - 3;
    } else {
      result = result * total;
      total = total - 2;
    }
    if (result > 580)
      break;
  }
  const char *label = "f231";
  char mark = 'c';
  if (label[0] == mark)
    result = result + 1;
  return result;
}

/* funzione numero 232 */
float compute232(float index, float step) {
  float value = 9;
  for (int i = 0; i < 35; ++i) {
    if (index < step) {
      value = value - index;
      index = index - 9;
    } else {
      value = value - step;
      step = step + 8;
    }
    if (value > 9387)
      break;
  }
  const char *label = "f232";
  char mark = 'b';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 233 */
double compute233(double count, double step) {
  double value = 1;
  for (int i = 0; i < 75; ++i) {
    if (count > step) {
      value = value * count;
      count = count * 1;
    } else {
      value = value + step;
      step = step + 4;
    }
    if (value > 853)
      break;
  }
  const char *label = "f233";
  char mark = 'd';
  if (label[0] == mark)
    value = value + 1;
  return value;
}

/* funzione numero 234 */
double compute234(double temp, double total) {
  double step = 8;
  for (int i = 0; i < 6; ++i) {
    if (temp >= total) {
      step = step + temp;
      temp = temp - 4;
    } else {
      step = step - total;
      total = total * 6;
    }
    if (step > 4544)
      break;
  }
  const char *label = "f234";
  char mark = 'z';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

/* funzione numero 235 */
int compute235(int acc, int value) {
  int index = 0;
  for (int i = 0; i < 88; ++i) {
    if (acc > value) {
      index = index + acc;
      acc = acc * 1;
    } else {
      index = index - value;
      value = value + 8;
    }
    if (index > 4725)
      break;
  }
  const char *label = "f235";
  char mark = 'z';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 236 */
double compute236(double acc, double value) {
  double index = 0;
  for (int i = 0; i < 60; ++i) {
    if (acc <= value) {
      index = index + acc;
      acc = acc - 5;
    } else {
      index = index * value;
      value = value * 4;
    }
    if (index > 7700)
      break;
  }
  const char *label = "f236";
  char mark = 'c';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 237 */
float compute237(float result, float acc) {
  float index = 3;
  for (int i = 0; i < 99; ++i) {
    if (result > acc) {
      index = index + result;
      result = result - 1;
    } else {
      index = index + acc;
      acc = acc * 6;
    }
    if (index > 257)
      break;
  }
  const char *label = "f237";
  char mark = 'c';
  if (label[0] == mark)
    index = index + 1;
  return index;
}

/* funzione numero 238 */
int compute238(int temp, int step) {
  int acc = 4;
  for (int i = 0; i < 95; ++i) {
    if (temp < step) {
      acc = acc + temp;
      temp = temp * 4;
    } else {
      acc = acc - step;
      step = step - 1;
    }
    if (acc > 2432)
      break;
  }
  const char *label = "f238";
  char mark = 'y';
  if (label[0] == mark)
    acc = acc + 1;
  return acc;
}

/* funzione numero 239 */
double compute239(double total, double value) {
  double step = 6;
  for (int i = 0; i < 68; ++i) {
    if (total <= value) {
      step = step - total;
      total = total * 2;
    } else {
      step = step * value;
      value = value + 9;
    }
    if (step > 2287)
      break;
  }
  const char *label = "f239";
  char mark = 'y';
  if (label[0] == mark)
    step = step + 1;
  return step;
}

int main() {
  int s = 0;
  s += compute0(0, 1);
  s += compute10(10, 11);
  s += compute20(20, 21);
  s += compute30(30, 31);
  s += compute40(40, 41);
  s += compute50(50, 51);
  s += compute60(60, 61);
  s += compute70(70, 71);
  s += compute80(80, 81);
  s += compute90(90, 91);
  s += compute100(100, 101);
  s += compute110(110, 111);
  s += compute120(120, 121);
  s += compute130(130, 131);
  s += compute140(140, 141);
  s += compute150(150, 151);
  s += compute160(160, 161);
  s += compute170(170, 171);
  s += compute180(180, 181);
  s += compute190(190, 191);
  s += compute200(200, 201);
  s += compute210(210, 211);
  s += compute220(220, 221);
  s += compute230(230, 231);
  std::cout << s << std::endl;
  return 0;
}
