#include <iostream>
#include <string>
#include <vector>

template <typename T>
std::ostream &operator<<(std::ostream &os, const std::vector<T> &vec) {
  os << "[";
  for (size_t i = 0; i < vec.size(); ++i) {
    os << vec[i];
    if (i != vec.size() - 1) {
      os << ", "; // Add separator between elements
    }
  }
  os << "]";
  return os; // Return stream to allow chaining (e.g., cout << v << endl;)
}

template <typename T> T max(const std::vector<T> &vec) {
  T res = vec[0];
  if (vec.size() == 1) {
    return res;
  }
  for (int i = 1; i < vec.size(); ++i) {
    if (vec[i] > res) {
      res = vec[i];
    }
  }
  return res;
}

template <typename T> T min(const std::vector<T> &vec) {
  T res = vec[0];
  if (vec.size() == 1) {
    return res;
  }
  for (int i = 1; i < vec.size(); ++i) {
    if (vec[i] < res) {
      res = vec[i];
    }
  }
  return res;
}

template <typename T> float mean(const std::vector<T> &vec) {
  float mean = 0;
  for (T element : vec) {
    mean += element;
  }
  if (vec.size() == 0) {
    return 0;
  }
  return mean / vec.size();
}

std::vector<std::string> split(std::string string, const char splitChar) {
  std::vector<std::string> result = {};
  std::string currentString = "";
  for (char ch : string) {
    if (ch == splitChar) {
      result.push_back(currentString);
      currentString = "";
    } else {
      currentString += ch;
    }
  }
  result.push_back(currentString);
  return result;
}

template <typename T> bool isIn(T item, std::vector<T> vector) {
  for (T thing : vector) {
    if (item == thing) {
      return true;
    }
  }
  return false;
}
