#! /bin/bash

out=""
mrk=".0"

function mark_being
{
#	echo -n "[$mrk] >> "
	case "$1" in
		c)
			# c : need comma when next adding
			mrk=`echo $mrk | cut -c 1-$((${#mrk}-1))`
			mrk=$mrk"1"
			;;
		n)
			# n : new
			mrk=$mrk"0"
			;;
		b)
			# b : back
			mrk=`echo $mrk | cut -c 1-$((${#mrk}-1))`
			;;
		r)
			# r : reset
			mrk=`echo $mrk | cut -c 1-$((${#mrk}-1))`
			mrk=$mrk"0"
			;;
	esac
#	echo "[$mrk]"
}

function is_first
{
	mk=`echo $mrk | cut -c ${#mrk}`
	if [ $mk = "0" ]; then
		return 1
	fi
	return 0
}

function add_comma
{
	is_first
	if [ $? -eq 0 ]; then
		echo -n "," >> $out
	fi
}

function is_addable
{
	mk=`echo $mrk | cut -c ${#mrk}`
	if [ $mk = "0" ]; then
		return 1
	fi

	return 0
}

function add_json_value_string
{
	add_comma
	echo -n "\"$1\"" >> $out
	mark_being c
}

function add_json_value_number
{
	add_comma
	echo -n $2 >> $out
	mark_being c
}


function add_json_value_true
{
	add_comma
	echo -n "true" >> $out
	mark_being c
}

function add_json_value_false
{
	add_comma
	echo -n "false" >> $out
	mark_being c
}

function add_json_value_null
{
	add_comma
	echo -n "null" >> $out
	mark_being c
}

function add_json_object
{
	add_comma
	echo -n "{" >> $out
	mark_being n
}

function add_json_object_emptyvalue
{
	add_comma
	echo -n "\"$1\":" >> $out
	mark_being r
}

function add_json_object_stringvalue
{
	add_comma
	echo -n "\"$1\":" >> $out
	echo -n "\"$2\"" >> $out
	mark_being c
}

function add_json_object_numbervalue
{
	add_comma
	echo -n "\"$1\":" >> $out
	echo -n $2 >> $out
	mark_being c
}

function add_json_object_trail
{
	echo -n "}" >> $out
	mark_being b
	mark_being c
}

function add_json_array
{
	add_comma
	echo -n "[" >> $out
	mark_being n
}

function add_json_array_trail
{
	echo -n "]" >> $out
	mark_being b
	mark_being c
}

function new_json_file
{
	out=$1
	rm -f $out
	touch $out
}


