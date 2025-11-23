#include <iostream>
using namespace std;

int main() {
    
    int num;
    int sumOfEven = 0,sumOfOdd = 0;

    cout << "Enter a number: ";
    cin >> num;

    while (num != -1) {  
        
        if (num > 0) {
            if (num % 2 == 0){
                sumOfEven += num;
            } else {
                sumOfOdd += num;
            }
        }else {
            cout << "Enter a possitive interger only! " << endl;
        }
        cout << "Enter a number: ";
        cin >> num;
    }
   
    cout << "Sum of even is: " << sumOfEven << endl;
    cout << "Sum of odd is: " << sumOfOdd << endl;
    
    return 0;
}
