#ifndef DATA_H
#define DATA_H

//STD
#include <string>
#include <vector>
#include <set>
#include <map>
#include <unordered_map>

namespace data
{
	template<typename Container>
	int ReadFile(const std::string& filename, const Container& container);
	template<typename Container>
	int WriteToFile(const std::string& filename, const Container& container);
	
	template<typename T>
	int ReadFile(const std::string& filename, const std::set<T>& container);
	template<typename T>
	int Readfile(const std::string& filename, const std::vector<T>& vec);
	template<typename T>
	int WriteToFile(const std::string& filename, const std::vector<T>& vec);
	
	int ReadFile(const std::string& filename, const std::string& str);
	int WriteToFile(const std::string& filename, const std::string& str);
	
	template<typename Key, typename Value>
	int ReadFile(const std::string& filename, const std::map<Key, Value> fmap);
	template<typename Key, typename Value>
	int ReadFile(const std::string& filename, const std::unordered_map<Key, Value> fmap);
	template<typename Key, typename Value>
	int WriteToFile(const std::string& filename, const std::map<Key, Value> fmap);
	template<typename Key, typename Value>
	int WriteToFile(const std::string& filename, const std::unordered_map<Key, Value> fmap);
	
	#define datafile "data.bin"
	int initialise();
	int update();
	
}

#endif
