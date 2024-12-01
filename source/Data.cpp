
#include <stdio.h>
#include "tasks.h"
#include <errno.h>

namespace data
{
	std::string datafile = "data.bin"
	int initialise()
	{
		FILE *file = fopen(filename.c_str(), "wb");
		
		if(file == NULL)
		{
			if(errno == EACCES)
			{
				printf("%sData file: Permission denied:%s %s\n", col(MAGENTA), col(RESET), strerror(errno))
			}
			else
			{
				printf("%sData file: Error opening file:%s %s\n", col(MAGENTA), col(RESET), strerror(errno));
			}
			return -1;
		}
		
		
		
		
		
		return 0;
	}
	
}
