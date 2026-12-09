#include "main.h"

/**
 * _printf - produces output according to a format
 * @format: format string containing the characters to print
 *
 * Return: number of characters printed
 */
int _printf(const char *format, ...)
{
	va_list args;
	int charcount = 0;
	int stringtrav = 0;
	char character;
	char *string;
	int argstring;

	if (format == NULL)
	return (-1);

	va_start(args, format);

	/* string traversal */
	while (format[stringtrav] != '\0')
	{
		if (format[stringtrav] != '%')
		{
			write(1, &format[stringtrav], 1);
			charcount++;
		}
		else
			if (format[stringtrav + 1] == '\0')
			{
				va_end(args);
				return (-1);
			}
		{
			switch (format[stringtrav + 1])
			{
			case '%':
				write(1, &format[stringtrav], 1);
				charcount++;
				stringtrav++;
				break;
			case 'c':
				character = va_arg(args, int);
				write(1, &character, 1);
				charcount++;
				stringtrav++;
				break;
			case 's':
				string = va_arg(args, char *);
				argstring = 0;
				if (string == NULL)
				{
					string = "(null)";
				}
				while (string[argstring] != '\0')
				{
					write(1, &string[argstring], 1);
					charcount++;
					argstring++;
				}
				stringtrav++;
				break;
			default:
				write(1, &format[stringtrav], 1);
				charcount++;
				if (format[stringtrav + 1] != '\0')
				{
					write(1, &format[stringtrav + 1], 1);
					charcount++;
					stringtrav++;
				}
				break;
			}
		}
		stringtrav++;
	}

	va_end(args);

	return (charcount);
}
