all:
	# build embeded text files
	xxd -i ./Source/Arizona/Standard/print.df > ./BuildTemps/ArizonaPrint.c
	xxd -i ./Source/Arizona/Standard/cast.df > ./BuildTemps/ArizonaCast.c
	xxd -i ./Source/Arizona/Standard/buffer.df > ./BuildTemps/ArizonaBuffer.c
	xxd -i ./Source/Arizona/Standard/current.df > ./BuildTemps/ArizonaCurrent.c
	xxd -i ./Source/Arizona/Standard/list.df > ./BuildTemps/ArizonaList.c
	xxd -i ./Source/Arizona/Standard/context.df > ./BuildTemps/ArizonaContext.c
	xxd -i ./Source/Arizona/Standard/check.df > ./BuildTemps/ArizonaCheck.c
	xxd -i ./Source/Arizona/Standard/error.df > ./BuildTemps/ArizonaError.c
	xxd -i ./Source/Arizona/Standard/json.df > ./BuildTemps/ArizonaJson.c
	xxd -i ./Source/Arizona/Standard/time.df > ./BuildTemps/ArizonaTime.c
	xxd -i ./Source/Arizona/Standard/anvil.df > ./BuildTemps/ArizonaAnvil.c
	xxd -i ./Source/Arizona/Standard/compile.df > ./BuildTemps/ArizonaCompile.c
	xxd -i ./Source/Arizona/Standard/just_run.df > ./BuildTemps/ArizonaJustRun.c

	# compile executables
	gcc ./Source/Main.c -Wall -Wextra -fsanitize=address -g -o ./../ArizonaDebug.elf
	gcc ./Source/Main.c -o ./../Arizona.elf
