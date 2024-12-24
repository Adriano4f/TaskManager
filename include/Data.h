#ifndef DATA_H
#define DATA_H

#include "tasks.h"

//STD
#include <string>
#include <vector>
#include <set>
#include <map>
#include <unordered_map>

// Defines
#define datafile "data.bin"
#define MAX_ALLOWED_SIZE_IO 1e5

namespace data
{
	int VerifySizeOnRead(const std::string& filename, const size_t& size);
	int FileVerification(FILE* file, const std::string filename);
	int fGetSize(FILE* file, const std::string& filename, size_t& size);
	
	template<typename Container>
	int fWritSize(FILE* file, const std::string& filename, Container container);
	template<typename Container>
	int fWritSize(FILE* file, const std::string& filename, Container container, size_t& size);
	
	template<typename Container>
	int ReadFile(const std::string& filename, const Container& container);
	template<typename Container>
	int WritToFile(const std::string& filename, const Container& container);
	
	template<typename T>
	int ReadFile(const std::string& filename, const std::set<T>& fset);
	
	int ReadFile(const std::string& filename, const std::set<std::string>& fset);
	int WritToFile(const std::string& filename, std::set<std::string>& fset);
	
	template<typename T>
	int Readfile(const std::string& filename, const std::vector<T>& vec);
	template<typename T>
	int WritToFile(const std::string& filename, const std::vector<T>& vec);
	
	int ReadFile(const std::string& filename, const std::string& str);
	int WritToFile(const std::string& filename, const std::string& str);
	
	template<typename Key, typename Value>
	int ReadFile(const std::string& filename, const std::map<Key, Value> fmap);
	int ReadFile(const std::string& filename, const std::map<std::string, std::vector<Task>> fmap);
	template<typename Key, typename Value>
	int ReadFile(const std::string& filename, const std::unordered_map<Key, Value> fmap);
	int WritToFile(const std::string& filename, const std::map<std::string, std::vector<Task>> fmap);
	
	
	int initialise();
	int update();
	
}

#endif
