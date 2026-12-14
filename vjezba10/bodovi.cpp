//#include <algorithm>
//#include <fstream>
//#include <iostream>
//#include <iterator>
//#include <numeric>
//#include <vector>
//using namespace std;
//
//
//
//int main() 
//{
//
//	ifstream ulaz("bodovi.txt");
//
//	vector<int> bodovi
//	{
//
//		istream_iterator<int>(ulaz),
//		istream_iterator<int>()
//
//
//	};
//
//	bool ispravni = all_of(bodovi.begin(), bodovi.end(), [](int b)
//		{
//
//			return b >= 0 && b <= 100;
//
//		});
//
//	double sum = accumulate(bodovi.begin(), bodovi.end(), 0.0);
//	double prosjek = sum / bodovi.size();
//
//	int prosli = count_if(bodovi.begin(), bodovi.end(), [](int b)
//		{
//
//			return b >= 50;
//
//		});
//
//	auto najbolji = max_element(bodovi.begin(), bodovi.end());
//}