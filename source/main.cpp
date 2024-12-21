#include <stdio.h>
#include "utils.h"
#include "tasks.h"
#include "cmdapi.h"

int main(void)
{
	cmd::init();
	uts::clear();
	while(true)
	TaskManager::Welcome();
	return 0;
}