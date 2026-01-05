#include <iostream>
#include <fstream>
#include <vector>
#include <cstdio>
#include <deque>
#include <regex>

using std::cout; using std::cerr;
using std::endl; using std::string;
using std::ifstream; using std::vector;

bool is_integer(std::string input){
  regex integer_expr("^(\\+|-)?[[:digit:]]+$");
  return regex_match(input,integer_expr);
}

bool is_float(std::string input){
  regex float_expr("^(\\+|-)?[[:digit:]]+\.?[[:digit:]]+$");
  return regex_match(input,float_expr);
}

bool is_number(std::string input){
  return (is_float(input) || is_integer(input));
}

bool is_null(std::string input){
  return (tolower(input) == "null" || tolower(input) == "na" || tolower(input) == "nan" || tolower(input) == "");
}

bool is_string(std::string input){
  return (!is_number(input) && !is_null(input));
}

int main(int argc, char *argv[]){
    if (argc >= 1){
        // std::cout<< argv[1];
        string filename(argv[1]);
        vector<char> field;
        std::deque<char> two_characters;
        char byte = 0;

        ifstream input_file(filename);
        if (!input_file.is_open()) {
            // cerr << 'Could not open the file - '';
            //      << filename << ''' << endl;
            return EXIT_FAILURE;
        }

        bool continue_next_line = 0;
        int current_field_index = 1;
        bool inside_string = 0;
        bool done = 0;
        int line_number = 0;
        int number_fields = 0;
        field.clear();
        char c;
        bool is_first_command = 1;
        bool is_last_command = 0;
        bool line_finished = 0;
        int buffer_length = 100;
        char * buffer = new char [buffer_length];
        std::vector<std::deque<std::string> > fields;
        std::vector<std::deque<std::string> > types;


        // read data as a block:
        // is.read (buffer,length);

        // auto size = input_file.tellg();
        // std::string str(size, '\0'); // construct string to stream size
        // input_file.seekg(0);
      // if (input_file.read(&str[0], size)){
          // std::cout << str << ' ' << size << '\n';
        while(input_file.good()) {
          input_file.read(buffer, buffer_length);
          std::streamsize size=input_file.gcount();
        // while (input_file.get(buffer,buffer_length)) {
        for (int i=0;i<size;i++){
          byte = buffer[i];

            // std::cout << byte;
            if (two_characters.size() < 2){

              two_characters.push_back(byte);
            }else{
                char character = two_characters.front();
                two_characters.pop_front();
                two_characters.push_back(byte);
                // while (!done){



                    // for (i=1;i<=length($0);i++){
                // int counter = 0;
                if (character == '\n' || input_file.eof()){
                    line_finished = 1;
                }else{
                    line_finished = 0;

                    // counter++;
                    if (inside_string){
                        if ((is_first_command) && (!is_last_command) && (character == ',')){
                            c = ':';
    												field.push_back(c);
                            c = 'd';
    												field.push_back(c);
                            c = ':';
    												field.push_back(c);
                        }else if ((is_first_command) && (!is_last_command) && (character == '\r')){
                            c = ':';
    												field.push_back(c);
                            c = 'r';
    												field.push_back(c);
                            c = ':';
    												field.push_back(c);
                        }else if (is_first_command && !is_last_command && (character == '\"') && (two_characters.front() != '\n' && two_characters.front() != ',')){
                            c = ':';
    												field.push_back(c);
                            c = 'q';
    												field.push_back(c);
                            c = ':';
    												field.push_back(c);
                        }else{
                            field.push_back(character);
                        }
                        if (character == '\"' && (two_characters.front() == '\n' || two_characters.front() == ',')){
                            inside_string = 0;
                        }
                    }else{
                        if (character == '\"'){
                            inside_string = 1;
                            field.push_back(character);
                        }else{
                            if (character == ',' || two_characters.front() == '\n'){
                                if (two_characters.front() == '\n' && character == ','){
                                    field.push_back(character);
                                    fields[current_field_index].append(field);
                                    field = '';
                                    current_field_index += 1;
                                    fields[current_field_index] = '';
                                }
                                else if (two_characters.front() == '\n'){
                                    field.push_back(character);
                                    fields[current_field_index].append(field);
                                    field = '';

                                }else{
                                    field.push_back(character);
                                    fields[current_field_index].append(field);
                                    field = '';
                                    current_field_index += 1;

                                }


                            }else{
                                field.push_back(character);
                            }
                        }

                    }
                  }

                // }
                if (line_finished){
                    if (line_number == 0){
                        field = '';
                        // for (i=1;i<=current_field_index;i++){
                        //     $i = fields[i];
                        // }
                        // NF = current_field_index;
                        // $1 = $1;
                        number_fields = current_field_index;
                        continue_next_line = 0;
                        done = 1;
                        line_number++;
                    }else{
                        if (inside_string){
                            continue_next_line = 1;
                            // records_skipped += 1;
                            done = 0;
                        }
                        if (number_fields > current_field_index){
                            continue_next_line = 1;
                            // records_skipped += 1;
                            done = 0;
                        }else{
                            continue_next_line = 0;
                            field = '';
                            // for (i=1;i<=current_field_index;i++){
                            //     $i = fields[i];
                            // }
                            // NF = current_field_index;
                            // $1 = $1;
                            done = 1;
                            line_number++;
                        }
                    }

                    if (!continue_next_line){
                        current_field_index = 1;
                        inside_string = 0;
                        for (char i : line) {
                            // std::cout << i;
                            fwrite(&i, sizeof(i), 1, stdout );
                        }
                        char c = '\n';
                        fwrite(&c, sizeof(c), 1, stdout );
                        // std::cout<<'\n';
                        // std::cout<< line.size();
                        // cout << endl;

                        // cout << &line;
                        line.clear();
                        // field = '';
                    }else{
                        c = ':';
    										field.push_back(c);
                        c = 'n';
    										field.push_back(c);
                        c = ':';
    										field.push_back(c);
                    }
                }

                // }

            }

        }
      }
        char character = two_characters.front();
        if (inside_string){
            if ((is_first_command) && (!is_last_command) && (character == ',')){
                c = ':';
                field.push_back(c);
                c = 'd';
                field.push_back(c);
                c = ':';
                field.push_back(c);
            }else if ((is_first_command) && (!is_last_command) && (character == '\r')){
                c = ':';
                field.push_back(c);
                c = 'r';
                field.push_back(c);
                c = ':';
                field.push_back(c);
            }else if (is_first_command && !is_last_command && (character == '\"') && (two_characters.front() != '\n' && two_characters.front() != ',')){
                c = ':';
                field.push_back(c);
                c = 'q';
                field.push_back(c);
                c = ':';
                field.push_back(c);
            }else{
                field.push_back(character);
            }
            if (character == '\"' && (two_characters.front() == '\n' || two_characters.front() == ',')){
                inside_string = 0;
            }
        }else{
            if (character == '\"'){
                inside_string = 1;
                field.push_back(character);
            }else{
                if (character == ',' || two_characters.front() == '\n'){
                    if (two_characters.front() == '\n' && character == ','){
                        field.push_back(character);
                        // fields[current_field_index].append(field);
                        // field = '';
                        current_field_index += 1;
                        // fields[current_field_index] = '';
                    }
                    else if (two_characters.front() == '\n'){
                        field.push_back(character);
                        // fields[current_field_index].append(field);
                        // field = '';

                    }else{
                        field.push_back(character);
                        // fields[current_field_index].append(field);
                        // field = '';
                        current_field_index += 1;

                    }


                }else{
                    field.push_back(character);
                }
            }

        }
        for (char i : line) {
            // std::cout << i;
            fwrite(&i, sizeof(i), 1, stdout );
        }
        c = '\n';
        fwrite(&c, sizeof(c), 1, stdout );
        // std::cout<< line.size();
        // cout << endl;
        // fwrite( &line, sizeof(line), 1, stdout );
        // cout << &line;
        line.clear();
        // for (const auto &i : characters) {
        //     cout << i << '-';
        // }
        // cout << endl;

        input_file.close();
        delete buffer;
        return EXIT_SUCCESS;
    }else{
        // delete buffer;
        return EXIT_FAILURE;
    }
}
