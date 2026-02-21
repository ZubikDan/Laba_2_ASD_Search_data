#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <sstream>
#include <cmath>  
#include <chrono> 
#include <fstream>
#include <ctime>

using namespace std;
using namespace std::chrono;

struct date
{
    int m, d, y;
};

struct students
{
    date date;
    string snils;
    string name;
    string ezm;
};

// Перегрузка оператора вывода для date
ostream& operator<<(ostream& os, const date& d) {
    static vector<string> months = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    if (d.m >= 1 && d.m <= 12) {
        os << d.d << " " << months[d.m - 1] << " " << d.y;
    } else {
        os << "Invalid Date";
    }
    return os;
}

// Перегрузка оператора вывода для students
ostream& operator<<(ostream& os, const students& s) {
    os << s.name << " || " << s.snils << " || " << s.date << " || " << s.ezm;
    return os;
}

class Laba2 {
private:
    // Функция для преобразования строки даты в числовой формат
    long long date_to_num(const string& date_str) {
        static map<string, int> months = {
            {"January",1},{"February",2},{"March",3},{"April",4},
            {"May",5},{"June",6},{"July",7},{"August",8},
            {"September",9},{"October",10},{"November",11},{"December",12}
        };
        
        int d, y; 
        string m;
        istringstream(date_str) >> d >> m >> y;
        auto it = months.find(m);
        return it != months.end() ? y * 10000LL + it->second * 100LL + d : 0;
    }

    // Функция для извлечения части даты из строки
    string get_date_part(const string& line) {
        size_t p1 = line.find("||"), p2 = line.find("||", p1+2), p3 = line.find("||", p2+2);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) return ""; 
        string date = line.substr(p2+2, p3-p2-2);
        size_t start = date.find_first_not_of(" "), end = date.find_last_not_of(" ");
        return start != string::npos ? date.substr(start, end-start+1) : "";
    }

    // Функция для извлечения имени из строки
    string get_name_part(const string& line) {
        size_t p1 = line.find("||");
        if (p1 == string::npos) return "";
        string name = line.substr(0, p1);
        size_t start = name.find_first_not_of(" "), end = name.find_last_not_of(" ");
        return start != string::npos ? name.substr(start, end-start+1) : "";
    }

    // Функция для извлечения СНИЛС из строки
    string get_snils_part(const string& line) {
        size_t p1 = line.find("||"), p2 = line.find("||", p1+2);
        if (p1 == string::npos || p2 == string::npos) return "";
        string snils = line.substr(p1+2, p2-p1-2);
        size_t start = snils.find_first_not_of(" "), end = snils.find_last_not_of(" ");
        return start != string::npos ? snils.substr(start, end-start+1) : "";
    }

    // Функция для извлечения ЕЗМ из строки
    string get_ezm_part(const string& line) {
        size_t p3 = line.find("||");
        for (int i = 0; i < 2 && p3 != string::npos; i++) {
            p3 = line.find("||", p3+2);
        }
        if (p3 == string::npos) return "";
        string ezm = line.substr(p3+2);
        size_t start = ezm.find_first_not_of(" "), end = ezm.find_last_not_of(" ");
        return start != string::npos ? ezm.substr(start, end-start+1) : "";
    }

    // Функция для преобразования числовой даты в структуру data
    date num_to_date(long long date_num) {
        date result;
        result.y = date_num / 10000;
        result.m = (date_num % 10000) / 100;
        result.d = date_num % 100;
        return result;
    }

public:
    template<typename TimePoint>
    void calculate_time(TimePoint start, TimePoint stop) {
        auto duration = chrono::duration_cast<chrono::microseconds>(stop - start);
        cout << "Время затрачено: " << duration.count() << " микросекунд" << endl;
    }

   void read_sort_arr(students arr_abit_sort[], int& size, ifstream& file) {
    vector<pair<long long, students>> temp;
    string line;
    getline(file, line); 
    
    while (getline(file, line) && temp.size() < size) {
        if (line.empty()) continue;
        
        students student;
        
        student.name = get_name_part(line);
        student.snils = get_snils_part(line);
        
        string date_str = get_date_part(line);
        long long date_num = date_to_num(date_str);
        
        student.ezm = get_ezm_part(line);
        
        if (date_num != 0) {
            student.date.y = date_num / 10000;
            student.date.m = (date_num % 10000) / 100;
            student.date.d = date_num % 100;
            
            temp.push_back({date_num, student});
        }
    }
    
    // Используем лямбда-функцию для сравнения только по дате
    sort(temp.begin(), temp.end(), 
         [](const pair<long long, students>& a, const pair<long long, students>& b) {
             return a.first < b.first; // Сравниваем только по дате (long long)
         });
    
    for (int i = 0; i < temp.size() && i < size; i++) {
        arr_abit_sort[i] = temp[i].second;
    }
    size = temp.size();
}

    void read(vector<students>& vector_abit, ifstream& abitur_file) {
        vector_abit.clear(); // Очищаем вектор, а не задаем размер
        string line;

        getline(abitur_file, line);
        
        while (getline(abitur_file, line)) {
            if (line.empty()) continue;
            
            students student;

            student.name = get_name_part(line);
            student.snils = get_snils_part(line);
            
            string date_str = get_date_part(line);
            if (!date_str.empty()) {
                long long date_num = date_to_num(date_str);
                student.date = num_to_date(date_num);
            }
            
            student.ezm = get_ezm_part(line);
            
            vector_abit.push_back(student);
        }
    }

    void read(students arr_abit[], int &size, ifstream &abitur_file) {
        string line;
        getline(abitur_file, line);
        int index = 0;
        
        while (getline(abitur_file, line) && index < size) {  
            if (line.empty()) continue;
            
            students student;
            
            student.name = get_name_part(line);
            student.snils = get_snils_part(line);
            
            string date_str = get_date_part(line);
            if (!date_str.empty()) {
                long long date_num = date_to_num(date_str);
                if (date_num != 0) {
                    student.date.y = date_num / 10000;
                    student.date.m = (date_num % 10000) / 100;
                    student.date.d = date_num % 100;
                }
            }
            
            student.ezm = get_ezm_part(line);
            
            arr_abit[index] = student;
            index++;
        }
        size = index;
    }

    void delete_abitur(students arr_abit[], int& size, const string& date_str) {
        long long date_num = date_to_num(date_str);
        if (date_num == 0) return; 
        
        date target_date;
        target_date.y = date_num / 10000;
        target_date.m = (date_num % 10000) / 100;
        target_date.d = date_num % 100;
        
        int new_size = 0;
        for (int i = 0; i < size; i++) {
            if (arr_abit[i].date.d != target_date.d || 
                arr_abit[i].date.m != target_date.m || 
                arr_abit[i].date.y != target_date.y) {
                arr_abit[new_size++] = arr_abit[i];
            }
        }
        
        // Обновляем размер
        size = new_size;
    }

    void delete_abitur(vector<students>& vector_abit, const string& date_str) {
        long long date_num = date_to_num(date_str);
        if (date_num == 0) return; 
        
        date target_date;
        target_date.y = date_num / 10000;
        target_date.m = (date_num % 10000) / 100;
        target_date.d = date_num % 100;
        
        vector_abit.erase(
            remove_if(vector_abit.begin(), vector_abit.end(),
                [&](const students& s) {
                    return s.date.d == target_date.d && 
                           s.date.m == target_date.m && 
                           s.date.y == target_date.y;
                }),
            vector_abit.end()
        );
    }

    int jump_search(students arr[], int size, string target_date) {
        long long target_num = date_to_num(target_date);
        if (target_num == 0) 
            return -1;
        
        int jump = sqrt(size);
        int prev = 0;

        while (prev < size && get_date_num(arr[min(jump, size)-1]) < target_num) {
            prev = jump;
            jump += sqrt(size);
            if (prev >= size) 
                return -1;
        }
        
        for (int i = prev; i < min(jump, size); i++) {
            if (get_date_num(arr[i]) == target_num) {
                return i;
            }
        }
        return -1;
    }

    long long get_date_num(const students& student) {
        return student.date.y * 10000LL + student.date.m * 100LL + student.date.d;
    }

    int line_search(const vector<students>& arr, const string& date_str) {
        long long date_num = date_to_num(date_str);
        if (date_num == 0) return -1;
        
        date target_date;
        target_date.y = date_num / 10000;
        target_date.m = (date_num % 10000) / 100;
        target_date.d = date_num % 100;
        
        for (int i = 0; i < arr.size(); i++) {
            if (arr[i].date.d == target_date.d && 
                arr[i].date.m == target_date.m && 
                arr[i].date.y == target_date.y) {
                return i;
            }
        }
        return -1;
    }

    int line_search(students arr_abit[], int size, string date_str) {
        long long date_num = date_to_num(date_str);
        if (date_num == 0) return -1;
        
        date target_date;
        target_date.y = date_num / 10000;
        target_date.m = (date_num % 10000) / 100;
        target_date.d = date_num % 100;
        
        for (int i = 0; i < size; i++) {
            if (arr_abit[i].date.d == target_date.d && 
                arr_abit[i].date.m == target_date.m && 
                arr_abit[i].date.y == target_date.y) {
                return i;
            }
        }
        return -1;
    }
};



int main() {
    ifstream abitur_file("out_file");
    if (abitur_file.is_open()) {
        int n = 10;
        Laba2 Alg_serch;
        
        vector<students> vector_abit; 
        students arr_abit_nosort[n];
        students arr_abit_sort[n];
        int sorted_size = n;

        string search_data;
        auto start = high_resolution_clock::now();

        cout << "Запись данных:" << endl;
        
        start = high_resolution_clock::now();
        Alg_serch.read(vector_abit, abitur_file);
        Alg_serch.calculate_time(start, high_resolution_clock::now());

        abitur_file.close();

        abitur_file.open("out_file");
        start = high_resolution_clock::now();
        Alg_serch.read(arr_abit_nosort, n, abitur_file);
        Alg_serch.calculate_time(start, high_resolution_clock::now());
        abitur_file.close();

        abitur_file.open("out_file");
        start = high_resolution_clock::now();
        Alg_serch.read_sort_arr(arr_abit_sort, sorted_size, abitur_file);
        Alg_serch.calculate_time(start, high_resolution_clock::now());
        abitur_file.close();

        cout << "\nПоиск:" << endl;
        cout << "Что ищем (дата) - ";
        getline(cin, search_data);

        start = high_resolution_clock::now();
        cout << "Поиск в векторе - " << Alg_serch.line_search(vector_abit, search_data) << endl;
        Alg_serch.calculate_time(start, high_resolution_clock::now());
        start = high_resolution_clock::now();
        cout << "Поиск в несортированном массиве - " << Alg_serch.line_search(arr_abit_nosort, n, search_data) << endl;
        Alg_serch.calculate_time(start, high_resolution_clock::now());
        start = high_resolution_clock::now();
        cout << "Поиск в отсортированном массиве - " << Alg_serch.jump_search(arr_abit_sort, sorted_size, search_data) << endl;
        Alg_serch.calculate_time(start, high_resolution_clock::now());

        // cout << "\nУдаление:" << endl;
        // cout << "Что удаляем (дата) - ";
        // getline(cin, search_data);
        
        // int original_vector_size = vector_abit.size();
        // int original_array_size = n;
        
        // start = high_resolution_clock::now();
        // Alg_serch.delete_abitur(vector_abit, search_data);
        // Alg_serch.calculate_time(start, high_resolution_clock::now());
        // start = high_resolution_clock::now();
        // Alg_serch.delete_abitur(arr_abit_nosort, n, search_data);
        // Alg_serch.calculate_time(start, high_resolution_clock::now());
        // start = high_resolution_clock::now();
        // Alg_serch.delete_abitur(arr_abit_sort, sorted_size, search_data);
        // Alg_serch.calculate_time(start, high_resolution_clock::now());

        // cout << "Удалено записей: " << endl;
        // cout << "Из вектора: " << original_vector_size - vector_abit.size() << endl;
        // cout << "Из массива: " << original_array_size - n << endl;
        // cout << "Из отсортированного массива: " << (sorted_size < original_array_size ? original_array_size - sorted_size : 0) << endl;

        // cout << "\nПроверка поиска после удаления:" << endl;
        // cout << "Что ищем (дата) - ";
        // getline(cin, search_data);

        // cout << "Поиск в векторе - " << Alg_serch.line_search(vector_abit, search_data) << endl;
        // cout << "Поиск в несортированном массиве - " << Alg_serch.line_search(arr_abit_nosort, n, search_data) << endl;
        // cout << "Поиск в отсортированном массиве - " << Alg_serch.jump_search(arr_abit_sort, sorted_size, search_data) << endl;


        
    } else {
        cout << "Файл не открыт" << endl;
    }
    return 0;
}