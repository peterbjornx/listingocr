CXXFLAGS=-Iinc -I/usr/include/opencv4
LDLIBS=-lopencv_core -lopencv_imgproc -lopencv_highgui -lopencv_freetype -lopencv_imgcodecs
OBJS=src/CharGrid.o src/NaiveOCR.o src/OCREditor.o src/OCRGrid.o src/TextGrid.o src/TextView.o src/VIMLike.o src/listingocr.o
listingocr: $(OBJS)
	$(CXX) $(LDFLAGS) -o tool $(OBJS) $(LDLIBS)
