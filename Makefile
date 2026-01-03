app: main.cpp
	g++ main.cpp -I./include -o app.exe

clean:
	rm -f app.exe 
