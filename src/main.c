#include "include/main.h"
#include "include/lexer.h"
#include <stdlib.h>





char * get_input()
{
	printf("[Simple Language]> ");
	i32 length = 0;
	i32 capacity = 10;
	char * str = calloc( capacity, sizeof( char ) );
	i32 c = 0;
	while( ( c = getchar() ) != '\n' && c != EOF )
	{
		if( length >= capacity )
		{
			capacity *= 2;
			char * temp = realloc( str, capacity * sizeof( char ) );
			if( temp == NULL )
			{
				free( str );
				return NULL;
			}
			str = temp;
		}
		str[length++] = (char)c;
	}
	str[length] = '\0';
	return str;
}


u0 tokenize( char * str )
{
	Lexer * lexer = init_lexer( str );
	Token * token = NULL;
	while( ( token = lex( lexer ) ) != NULL )
	{
		printf( "Value:[%s] type:[%s] Line:[%i] col[%i]\n", token->value, type_to_string( token->type ), token->line_num, token->collumn );

		free( token->value );
		free( token );
	}
	free( lexer );
	return;
}


i32 main( i32 argc, char * argv[] )
{
	while( true )
	{
		char * input = get_input();
		tokenize( input );
		free( input );
	}
	return 0;
}
