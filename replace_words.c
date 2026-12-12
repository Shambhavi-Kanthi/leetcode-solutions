
char* replaceWords(char** dictionary, int dictionarySize, char* sentence) {
    char *result = (char*)malloc(1000005 * sizeof(char));
    int i = 0, k = 0;

    while (sentence[i] != '\0') {
        int start = i;

        // Find the end of the current word
        while (sentence[i] != ' ' && sentence[i] != '\0') {
            i++;
        }

        int wordLen = i - start;
        int minLen = wordLen;
        int found = 0;

        // Check every root in the dictionary
        for (int j = 0; j < dictionarySize; j++) {
            int rootLen = strlen(dictionary[j]);

            // Root must be a prefix of the word
            if (rootLen <= wordLen) {
                if (strncmp(sentence + start, dictionary[j], rootLen) == 0) {
                    if (!found || rootLen < minLen) {
                        minLen = rootLen;
                        found = 1;
                    }
                }
            }
        }

        // Copy the shortest matching root or original word
        if (found) {
            strncpy(result + k, sentence + start, minLen);
            k += minLen;
        } else {
            strncpy(result + k, sentence + start, wordLen);
            k += wordLen;
        }

        // Copy the space if present
        if (sentence[i] == ' ') {
            result[k++] = ' ';
            i++;
        }
    }

    result[k] = '\0';

    return result;
}
