#include "data.h"
#include "utils.h"
#include "tasks.h"

// STD
#include <stdio.h>
#include <errno.h>
#include <cstdint>
#include <cstring>

template <typename T>
struct is_specialization_of_set : std::false_type {};

template <typename... Args>
struct is_specialization_of_set<std::set<Args...>> : std::true_type {};

namespace data
{
	/* 
		Generical Container -> Read & Write
	*/
	
	// Container Read
	template<typename Container>
	int 
	ReadFile(const std::string& filename, Container& container)
	{
		return 0;
	}

	// Container Write
	template<typename Container>
	int
	WriteToFile(const std::string& filename, const Container& container)
	{	
		FILE* file = fopen(filename.c_str(), "ab");
		if(file == NULL)
		{
			if(errno == EACCES)
			{
				printf("%s%s file: Error opening file -> Permission denied:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1111;
			}
			else
			{
				printf("%s%s file: Error opening file:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1110;
			}
			
		}
		int64_t size = container.size();
		fwrite(&size, sizeof(int64_t), 1, file);
		for(auto it = container.begin();  it != container.end(); ++it)
			fwrite(&(*it), sizeof(*it), 1, file);
		fclose(file);
		return 0;
	}
	
	
	/* 
		Vector and String -> Read & Write / Set -> Read
	*/
	
	// Set Read
	template<typename T>
	int
	ReadFile(const std::string& filename, std::set<T>& container)
	{	
		FILE* file = fopen(filename.c_str(), "rb");
		if(file == NULL)
		{
			if(errno == EACCES)
			{
				printf("%s%s file: Error opening file -> Permission denied:%s %s%s%s\n",
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1111;
			}
			else
			{
				printf("%s%s file: Error opening file:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1110;
			}
			
		}
		int64_t size;
		fwrite(&size, sizeof(int64_t), 1, file);
		for(int64_t i = 0; i < size; ++i)
		{
			T value;
			fwrite(&value, sizeof(T), 1, file);
		}
		fclose(file);
		return 0;
	}

	// Vector Read
	template<typename T>
	int
	ReadFile(const std::string& filename, std::vector<T>& vec)
	{	
		FILE* file = fopen(filename.c_str(), "rb");
		if(file == NULL)
		{
			if(errno == EACCES)
			{
				printf("%s%s file: Error opening file -> Permission denied:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1111;
			}
			else
			{
				printf("%s%s file: Error opening file:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1110;
			}
			
		}
		int64_t size;
		fread(&size, sizeof(int64_t), 1, file);
		fread(vec.data(), sizeof(T), size, file);
		fclose(file);
		return 0;
	}
	
	// String Write
	template<typename T>
	int
	WriteToFile(const std::string& filename, const std::vector<T>& vec)
	{	
		FILE* file = fopen(filename.c_str(), "ab");
		if(file == NULL)
		{
			if(errno == EACCES)
			{
				printf("%s%s file: Error opening file -> Permission denied:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1111;
			}
			else
			{
				printf("%s%s file: Error opening file:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1110;
			}
			
		}
		int64_t size = vec.size();
		fwrite(&size, sizeof(int64_t), 1, file);
		vec.resize(size);
		fwrite(vec.data(), sizeof(T), size, file);
		fclose(file);
		return 0;
	}
	
	// String Read
	int 
	ReadFile(const std::string& filename, std::string& str)
	{	
		FILE* file = fopen(filename.c_str(), "rb");
		if(file == NULL)
		{
			if(errno == EACCES)
			{
				printf("%s%s file: Error opening file -> Permission denied:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1111;
			}
			else
			{
				printf("%s%s file: Error opening file:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1110;
			}
			
		}
		int64_t size;
		fread(&size, sizeof(int64_t), 1, file);
		str.resize(size);
		fread(str.data(), sizeof(char), size, file);
		fclose(file);
		return 0;
	}

	// String Write
	int 
	WriteToFile(const std::string& filename, const std::string& str)
	{	
		FILE* file = fopen(filename.c_str(), "ab");
		if(file == NULL)
		{
			if(errno == EACCES)
			{
				printf("%s%s file: Error opening file -> Permission denied:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1111;
			}
			else
			{
				printf("%s%s file: Error opening file:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1110;
			}
			
		}
		int64_t size = str.size();
		fwrite(&size, sizeof(int64_t), 1, file);
		fwrite(str.data(), sizeof(char), size, file);
		fclose(file);
		return 0;
	}
	
	/* 
		Map and Unordered_Map -> Read & Write
	*/
	
	// Map Read
	template<typename Key, typename Value>
	int
	ReadFile(const std::string& filename, std::map<Key, Value> fmap)
	{
		FILE* file = fopen(filename.c_str(), "rb");
		if(file == NULL)
		{
			if(errno == EACCES)
			{
				printf("%s%s file: Error opening file -> Permission denied:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1111;
			}
			else
			{
				printf("%s%s file: Error opening file:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1110;
			}
		}
		
		int64_t size = fmap.size();
		fread(&size, sizeof(int64_t), 1, file);
		for(int64_t i = 0; i<size; ++i)
		{
			Key key; Value value;
			fread(&key, sizeof(Key), 1, file);
			fread(&value, sizeof(Value), 1, file);
			fmap[key] = value;
		}
		fclose(file);
		return 0;
	}

	// Unordered_Map Read
	template<typename Key, typename Value>
	int
	ReadFile(const std::string& filename, std::unordered_map<Key, Value> fmap)
	{
		FILE* file = fopen(filename.c_str(), "rb");
		if(file == NULL)
		{
			if(errno == EACCES)
			{
				printf("%s%s file: Error opening file -> Permission denied:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1111;
			}
			else
			{
				printf("%s%s file: Error opening file:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1110;
			}
		}
		
		int64_t size = fmap.size();
		fread(&size, sizeof(int64_t), 1, file);
		for(int64_t i = 0; i<size; ++i)
		{
			Key key; Value value;
			fread(&key, sizeof(Key), 1, file);
			fread(&value, sizeof(Value), 1, file);
			fmap[key] = value;
		}
		fclose(file);
		return 0;
	}
	
	// Map Write
	template<typename Key, typename Value>
	int
	WriteToFile(const std::string& filename, const std::map<Key, Value> fmap)
	{
		FILE* file = fopen(filename.c_str(), "ab");
		if(file == NULL)
		{
			if(errno == EACCES)
			{
				printf("%s%s file: Error opening file -> Permission denied:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1111;
			}
			else
			{
				printf("%s%s file: Error opening file:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1110;
			}
		}
		
		int64_t size = fmap.size();
		fwrite(&size, sizeof(int64_t), 1, file);
		for(auto it = fmap.begin();  it != fmap.end(); ++it)
		{
			fwrite(&(it->first), sizeof(Key), 1, file);
			fwrite(&(it->second), sizeof(Value), 1, file);
		}
		fclose(file);
		return 0;
	}
	
	// Unordered_Map Write
	template<typename Key, typename Value>
	int
	WriteToFile(const std::string& filename, const std::unordered_map<Key, Value> fmap)
	{
		FILE* file = fopen(filename.c_str(), "ab");
		if(file == NULL)
		{
			if(errno == EACCES)
			{
				printf("%s%s file: Error opening file -> Permission denied:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1111;
			}
			else
			{
				printf("%s%s file: Error opening file:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return -1110;
			}
		}
		
		int64_t size = fmap.size();
		fwrite(&size, sizeof(int64_t), 1, file);
		for(auto it = fmap.begin();  it != fmap.end(); ++it)
		{
			fwrite(&(it->first), sizeof(Key), 1, file);
			fwrite(&(it->second), sizeof(Value), 1, file);
		}
		fclose(file);
		return 0;
	}

	int 
	initialise()
	{
		ReadFile(uts::col(datafile), TaskManager::dates);
		ReadFile(uts::col(datafile), TaskManager::tasks_by_date);
		return 0;
	}
	
	int
	update()
	{
		WriteToFile(uts::col(datafile), TaskManager::dates);
		WriteToFile(uts::col(datafile), TaskManager::tasks_by_date);
		return 0;
	}
	
}
