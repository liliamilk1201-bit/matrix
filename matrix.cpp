#include <iostream>
#include <iomanip>
#include <sstream> // для 8
#include <cmath> // для функції sqrt
using namespace std;

class MatrixMN
{
public:
    // 1) Дві приватні змінні m, n, що відповідають за розмір матриці
    int m, n;
    // 2) Приватна змінна, що зберігає динамічний масив елементів
    double *data;
    // 3) Конструктор за замовчуванням
    MatrixMN() : m(0), n(0), data(nullptr) {};
    // 3) Конструктор з розміром
    MatrixMN(int m, int n) : m(m), n(n) {
        data = new double[m * n];
        for (int i = 0; i < m * n; i++) {
        data[i] = 0;
    }
    }
    // 3) Конструктор з елементами
    MatrixMN(int m, int n, double *elements) : m(m), n(n) {
        data = new double[m * n];
        for (int i = 0; i < m * n; i++) {
            data[i] = elements[i];
        }
    }
    // Копірующий конструктор 
    MatrixMN(const MatrixMN& other) : m(other.m), n(other.n) {
    data = new double[m * n];
    for (int i = 0; i < m * n; i++) {
        data[i] = other.data[i];
    }
    }
    // 4) Деструктор
    ~MatrixMN()
    {
        delete[] data;
    }
    // 5) Публічний метод isZero(), який перевіряє чи всі елементи матриці нулі
    bool isZero() {
    for (int i = 0; i < m * n; i++) {
        if (data[i] != 0)
            return false;
    }
    return true;
    }
    // 6) Публічний метод getNorm(), який підраховує норму Фробеніуса
    double getNorm() {
    double sum = 0;
    for (int i = 0; i < m * n; i++) {
        sum += data[i] * data[i];
    }
    return sqrt(sum);
    }  
    // 7) Публічний метод add(MatrixMN a),  котрий приймає на вхід іншу матрицю та повертатиме результат як матрицю
    MatrixMN add(const MatrixMN& a){
    if (m != a.m || n != a.n) {
        cout << "Matrices have different sizes!" << endl;
        return MatrixMN();
    }
    MatrixMN result(m, n);
    for (int i = 0; i < m * n; i++) {
        result.data[i] = data[i] + a.data[i];
    }
    return result;
    }
    // 8) Публічний метод toString котрий повертатиме матрицю у формі форматованого рядка.
    string toString() {
    stringstream result;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            result << data[i * n + j] << " ";
        }
        result;
    }
    return result.str();
    }
    // 9) Перегрузити операції +(плюс) додавання матриці до матриці, додавання числа до матриці (поелементно)
    MatrixMN operator+(const MatrixMN& p) const {
    if (m != p.m || n != p.n) {
        cout << "Matrices have different sizes!" << endl;
        return MatrixMN();
    }
    // Додавання матриці
    MatrixMN result(m, n);
    for (int i = 0; i < m * n; i++) {
        result.data[i] = data[i] + p.data[i];
    }
    return result;
    }
    // Додавання поелементно
    MatrixMN operator+(double value) const {
    MatrixMN result(m, n);
    for (int i = 0; i < m * n; i++) {
        result.data[i] = data[i] + value;
    }
    return result;
    }
    // 10) Перегрузити операції -(мінус) віднімання  матриці від матриці, віднімання числа від матриці(поелементно).
    MatrixMN operator-(const MatrixMN& p) const {
    if (m != p.m || n != p.n) {
        cout << "Matrices have different sizes!" << endl;
        return MatrixMN();
    }
    // Додавання матриці
    MatrixMN result(m, n);
    for (int i = 0; i < m * n; i++) {
        result.data[i] = data[i] - p.data[i];
    }
    return result;
    }
    // Додавання поелементно
    MatrixMN operator-(double value) const {
    MatrixMN result(m, n);
    for (int i = 0; i < m * n; i++) {
        result.data[i] = data[i] - value;
    }
    return result;
    }
    // 11) Перегрузити операцію *(множення)  матриці на число
    MatrixMN operator*(double value) const {
    MatrixMN result(m, n);           
    for (int i = 0; i < m * n; i++) {
        result.data[i] = data[i] * value;  
    }
    return result;                   
    }

    void print() {
    for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++)
                cout << data[i * n + j] << " ";
            cout << endl;
        }
}
};
    // 12) Перегрузити операцію <<(вивід на екран)
    ostream& operator<<(ostream& os, const MatrixMN& mat) {
    for (int i = 0; i < mat.m; i++) {
        for (int j = 0; j < mat.n; j++) {
            os << setw(2) << mat.data[i * mat.n + j] << " ";
        }
        os << endl;
    }
    return os;
    }
int main()
{
    //1
    double elements1[] = {1, 2, 3, 4, 5, 6};
    double elements2[] = {6, 5, 4, 3, 2, 1};
    double elements3[] = {1,2,3,4,5,6,7,8,9,10,11,12};
    MatrixMN A; // порожня матриця
    MatrixMN B(2, 4); // заповниться нулями
    MatrixMN C(2, 3, elements1); // заповниться елементами з масиву
    MatrixMN D(2, 3, elements2); 
    MatrixMN E(3,4, elements3);
    cout << "Matrix A:" << endl << A << endl;
    cout << "Matrix B:" << endl << B << endl;
    cout << "Matrix C:" << endl << C << endl;
    cout << "Matrix D:" << endl << D << endl;
    cout << "Matrix E:" << endl << E << endl;
    //5
    cout << "Is A zero?" << (A.isZero() ? "Yes" : "No") << endl;
    cout << "Is B zero?" << (B.isZero() ? "Yes" : "No") << endl;
    cout << "Is C zero?" << (C.isZero() ? "Yes" : "No") << endl;
    //6
    cout << "Norm of B: " << B.getNorm() << endl;
    cout << "Norm of C: " << C.getNorm() << endl;
    //7
    MatrixMN P = C.add(D);
    cout << "Matrix C + D: " << endl << P << endl;
    MatrixMN H = C.add(E);
    cout << "Matrix C + E: " << endl << H << endl;
    //8
    cout << "Matrix C (toString):" << endl << C.toString() << endl;
    //
    MatrixMN m(2, 3, elements1);
    MatrixMN n(2, 3, elements2);
    //9
    MatrixMN l = m + n;    
    MatrixMN k = m + 5;    
    MatrixMN r = (m + n) + 3; 
    cout << "Matrix m + n: " << endl << l << endl;
    cout << "Matrix m + 5: " << endl << k << endl;
    cout << "Matrix (m + n) + 3: " << endl << r << endl;
    //10 
    MatrixMN L = m - n;    
    MatrixMN K = m - 5;    
    MatrixMN R = (m - n) - 3; 
    cout << "Matrix m - n: " << endl << L << endl;
    cout << "Matrix m - 5: " << endl << K << endl;
    cout << "Matrix (m - n) - 3: " << endl << R << endl;
    //11
    MatrixMN TP = m * 9;
    cout << "Matrix m * 9: " << endl << TP << endl;
    return 0;
}