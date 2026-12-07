import java.nio.*;
import java.nio.file.*;
import java.util.*;

public class D7 {
    public static void main(String[] args) throws Exception {

	List<String[]> adaps = new ArrayList<>();
	int state = 0;
	int reals = 0;
	for (String line : (Iterable<String>) Files.lines(Paths.get("7_tree_reads.txt"))::iterator) {
	    if (line.isBlank()) state++;
	    if (state == 0) {
		adaps.add(line.split(" "));
	    } else {
		if (!trim(line, adaps)) reals++;
	    }
	}
	System.out.println(reals);
	// 620 time=29s
    }

    private static boolean trim(String s, List<String[]> adaps) {
	if (s.length() == 0) return true;
	for (String[] adap : adaps) {
	    if (adap[0].length() + adap[1].length() <= s.length()
		&& s.startsWith(adap[0]) && s.endsWith(adap[1])) {
		String s2 = s.substring(adap[0].length(), s.length()-adap[1].length());
		if (trim(s2, adaps)) return true;
	    }
	}
	return false;
    }
}
