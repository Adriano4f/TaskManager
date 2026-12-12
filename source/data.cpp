#include "data.h"
#include "utils.h"

// STD
#include <stdio.h>
#include <errno.h>
#include <cstdint>
#include <cstring>


namespace data
{
	
	/*
		== I/O Handling Methods ==
	*/
	
	int 
	VerifySizeOnRead(const std::string& filename, const size_t& size)
	{
		if (size < 0 || size > MAX_ALLOWED_SIZE_IO) 
		{
			int err = -900;
			printf("%s%s file: Error %s[%d]%s reading file -> Error in serialization:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RED), err, uts::col(MAGENTA), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
			return err;
		}
		else 
			return 0;
	}
	
	int 
	FileVerification(FILE* file, const std::string filename)
	{
		if(file == NULL)
		{
			int err = 0;
			if(errno == EACCES)
			{
				err = -1111;
				printf("%s%s file: Error %s[%d]%s opening file -> Permission denied:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RED), err, uts::col(MAGENTA), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return err;
			}
			else
			{
				err = -1110;
				printf("%s%s file: Error %s[%d]%s opening file:%s %s%s%s\n", 
					uts::col(MAGENTA), filename.c_str(), uts::col(RED), err, uts::col(MAGENTA), uts::col(RESET), uts::col(RED), strerror(errno), uts::col(RESET));
					return err;
			}
		}
		else
			return 0;
	}
	
	int 
	fGetSize(FILE* file, const std::string& filename, size_t& size)
	{
		int err;
		fread(&size, sizeof(size_t), 1, file);
		err = VerifySizeOnRead(filename, size);
		if(err) 
			return err;
		else
			return 0;
	}
	
	template<typename Container>
	int 
	fWritSize(FILE* file, const std::string& filename, const Container &container)
	{
		int err;
		size_t size = container.size();
		fwrite(&size, sizeof(size_t), 1, file);
		err = VerifySizeOnRead(filename, size);
		if(err) 
			return err;
		else
			return 0;
	}
	
	template<typename Container>
	int 
	fWritSize(FILE* file, const std::string& filename, const Container &container, size_t &size)
	{
		int err;
		size = container.size();
		fwrite(&size, sizeof(size_t), 1, file);
		err = VerifySizeOnRead(filename, size);
		if(err)
			return err;
		else
			return 0;
	}
	
	/* 
		==	Generical Container -> Read & Writ ==
	*/
	
	// Container Read
	template<typename Container>
	int 
	ReadFile(const std::string& filename, Container &container)
	{
		return 0;
	}

	// Container Writ
	template<typename Container>
	int
	WritToFile(const std::string& filename, const Container &container)
	{	
		FILE* file = fopen(filename.c_str(), "wb");
		
		int err = FileVerification(file, filename);
		if(err) 
			return err;
		
		err = fWritSize(file, filename, container);
		if(err)
			return err;
		
		for (const auto& item : container) 
			fwrite(&item, sizeof(item), 1, file);
		
		fclose(file);
		return 0;
	}
	
	
	/* 
		Vector and String -> Read & Writ / Set -> Read
	*/
	
	// Set Read
	template<typename T>
	int
	ReadFile(const std::string& filename, std::set<T> &fset)
	{	
		FILE* file = fopen(filename.c_str(), "rb");
		
		int err = FileVerification(file, filename);
		if(err) 
			return err;
		
		size_t size;
		err = fGetSize(file, filename, size);
		if(err)
			return err;
		while(size--)
		{
			T value;
			fread(&value, sizeof(T), 1, file);
			fset.insert(value);
		}
		
		fclose(file);
		return 0;
	}
	
	// Set<String> -> Read
	int
	ReadFile(const std::string& filename, std::set<std::string> &fset)
	{	
		FILE* file = fopen(filename.c_str(), "rb");
		
		int err = FileVerification(file, filename);
		if(err) 
			return err;
		
		size_t size;
		err = fGetSize(file, filename, size);
		if(err)
			return err;
		size_t sz = size;
		for(size_t i = 0; i < sz; ++i)
		{
			err = fGetSize(file, filename, size);
			if(err)
				return err;
			std::string buffer(size, '\0');
			fread(buffer.data(), sizeof(char), size, file);
			fset.insert(buffer);
		}
		
		fclose(file);
		return 0;
	}
	
	// Set<String> Writ
	int
	WritToFile(const std::string& filename, const std::set<std::string> &fset)
	{	
		FILE* file = fopen(filename.c_str(), "wb");
		
		int err = FileVerification(file, filename);
		if(err) 
			return err;
		
		size_t size;
		err = fWritSize(file, filename, fset);
		if(err)
			return err;
		for (const auto& str : fset) 
		{
			err = fWritSize(file, filename, str, size);
			if (err)
				return err;
			fwrite(str.c_str(), sizeof(char), size, file);
		}
		
		fclose(file);
		return 0;
	}

	// Vector Read
	template<typename T>
	int
	ReadFile(const std::string& filename, std::vector<T> &vec)
	{	
		FILE* file = fopen(filename.c_str(), "rb");
		
		int err = FileVerification(file, filename);
		if(err) 
			return err;
		
		size_t size;
		err = fGetSize(file, filename, size);
		if(err)
			return err;
		vec.resize(size);
		fread(vec.data(), sizeof(T), size, file);
		
		fclose(file);
		return 0;
	}
	
	// Vector Writ
	template<typename T>
	int
	WritToFile(const std::string& filename, const std::vector<T> &vec)
	{	
		FILE* file = fopen(filename.c_str(), "wb");
		
		int err = FileVerification(file, filename);
		if(err) 
			return err;
		
		size_t size;
		err = fWritSize(file, filename, vec, size);
		if(err)
			return err;
		fwrite(vec.data(), sizeof(T), size, file);
		
		fclose(file);
		return 0;
	}
	
	// String Read
	int 
	ReadFile(const std::string& filename, std::string &str)
	{	
		FILE* file = fopen(filename.c_str(), "rb");
		
		int err = FileVerification(file, filename);
		if(err) 
			return err;
		
		size_t size;
		err = fGetSize(file, filename, size);
		if(err)
			return err;
		str.resize(size);
		fread(str.data(), sizeof(char), size, file);
		
		fclose(file);
		return 0;
	}

	// String Writ
	int 
	WritToFile(const std::string& filename, const std::string &str)
	{	
		FILE* file = fopen(filename.c_str(), "wb");
		
		int err = FileVerification(file, filename);
		if(err) 
			return err;
		
		size_t size;
		err = fWritSize(file, filename, str, size);
		if(err)
			return err;
		fwrite(str.data(), sizeof(char), size, file);
		
		fclose(file);
		return 0;
	}
	
	/* 
		Map and Unordered_Map -> Read & Writ
	*/
	
	// Map Read
	template<typename Key, typename Value>
	int
	ReadFile(const std::string& filename, std::map<Key, Value> &fmap)
	{
		FILE* file = fopen(filename.c_str(), "rb");
		
		int err = FileVerification(file, filename);
		if(err)
			return err;
		
		size_t size;
		err = fGetSize(file, filename, size);
		if(err)
			return err;
		while(size--)
		{
			std::pair<Key, Value> item;
			fread(&item, sizeof(item), 1, file);
			fmap[item.first] = item.second;
		}
		
		fclose(file);
		return 0;
	}

	// Map<String, Vector<Task>> Read
	int 
	ReadFile(const std::string& filename, std::map<std::string, std::vector<Task>> &fmap)
	{
		FILE* file = fopen(filename.c_str(), "rb");
		
		int err = FileVerification(file, filename);
		if(err) 
			return err;
		
		size_t size;
		err = fGetSize(file, filename, size);
		printf("\nSIZ:==== %d\n", size);
		if(err)
			return err;
		size_t sz = size;
		for(size_t i = 0; i < sz; ++i)
		{
			std::string key;
			err = fGetSize(file, filename, size);
			if(err)
				return err;
			key.resize(size);
			fread(key.data(), sizeof(char), size, file);
			
			std::vector<Task> value;
			err = fGetSize(file, filename, size);
			if(err)
				return err;
			value.resize(size);
			printf("%d\n", size);
			for(Task &val : value)
			{
				val.ReadFile(file, filename);
			}
			//TODO
			fmap[key] = value;
		}

		fclose(file);
		return 0;
	}
	
	// Unordered_Map Read
	template<typename Key, typename Value>
	int
	ReadFile(const std::string& filename, std::unordered_map<Key, Value> &fmap)
	{
		FILE* file = fopen(filename.c_str(), "rb");
		
		int err = FileVerification(file, filename);
		if(err) 
			return err;
		
		size_t size;
		err = fGetSize(file, filename, size);
		if(err)
			return err;
		while(size--)
		{
			std::pair<Key, Value> item;
			fread(&item, sizeof(item), 1, file);
			fmap[item.first] = item.second;
		}
		
		fclose(file);
		return 0;
	}
	
	// Map<String, Vector<Task>> Writ
	int
	WritToFile(const std::string& filename, const std::map<std::string, std::vector<Task>> &fmap)
	{
		FILE* file = fopen(filename.c_str(), "wb");
		
		int err = FileVerification(file, filename);
		if(err) 
			return err;
		
		size_t size;
		err = fWritSize(file, filename, fmap);
		if(err)
			return err;
		for(const auto& [key, value] : fmap) // Key -> std::string // value -> std::vector<Task>
		{
			err = fWritSize(file, filename, key, size);
			if(err)
				return err;
			fwrite(key.c_str(), sizeof(char), size, file);
			err = fWritSize(file, filename, value, size);
			if(err)
				return err;
			for(const Task &val : value)
				val.WritToFile(file, filename);
		}
		
		fclose(file);
		return 0;
	}

	int 
	initialise()
	{
		ReadFile(uts::col(datafile), TaskManager::dates); // set < string >
		ReadFile(uts::col(datafile), TaskManager::tasks_by_date); // map < string , vector < Task > >
		return 0;
	}
	
	int
	update()
	{
		WritToFile(uts::col(datafile), TaskManager::dates); // set < string >
		WritToFile(uts::col(datafile), TaskManager::tasks_by_date); // map < string , vector < Task > >
		return 0;
	}
	
}
