#include "MathHelper.h"

float Calculate(float ValueA, float ValueB, ECalculationType CalculationType)
{	
	switch (CalculationType)
	{
		case ECalculationType::Addition:
			return ValueA + ValueB;
		case ECalculationType::Subtraction:
			return ValueA - ValueB;
		case ECalculationType::Multiplication:
			return ValueA * ValueB;
		case ECalculationType::Division:
			return ValueA / ValueB;
	}
	return -1;
}
