#include "main.h"

/**
 * _printf - produces output according to a format
 * @format: a character string
 *
 * Return: number of characters printed, or -1 for errors
 */
int _printf(const char *format, ...)
{
	va_list args;
	int charcount = 0;
	int stringtrav = 0;
	unsigned char character;
	char *string;
	int argstring;

	if (format == NULL)
	return (-1);

	va_start(args, format);

	while (format[stringtrav] != '\0')
	{
		if (format[stringtrav] != '%')
		{
			write(1, &format[stringtrav], 1);
			charcount++;
		}
		else
		{
			if (format[stringtrav + 1] == '\0')
			{
				va_end(args);
				return (-1);
			}
			switch (format[stringtrav + 1])
			{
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
					string = "(null)";

				while (string[argstring] != '\0')
				{
					write(1, &string[argstring], 1);
					charcount++;
					argstring++;
				}
				stringtrav++;
				break;

			case '%':
				write(1, &format[stringtrav], 1);
				charcount++;
				stringtrav++;
				break;

			default:
				write(1, &format[stringtrav], 1);
				write(1, &format[stringtrav + 1], 1);
				charcount += 2;
				stringtrav++;
				break;
			}
		}
		stringtrav++;
	}

	va_end(args);
	return (charcount);
}
