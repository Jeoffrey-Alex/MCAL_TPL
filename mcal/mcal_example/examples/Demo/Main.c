#include "Mcal_Demo.h"
#include "Mcal_Demo_Core1.h"
#include "McalLib.h"

int main(void)
{
	if(Core_ID_0 == Mcal_GetCoreID())
    {
		Core0_main();
	}
	else
	{
		Core1_main();
	}

	return 0;
}

