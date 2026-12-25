#include <string>
using namespace std;

struct Data {
    string text;
};

int main() {


}




struct Data {
    string name;
};

int main() {
    vector<Data> arr;

    Data* z = new Data();

    z->name = "Hello";

    arr.push_back(*z);

    delete z;
}