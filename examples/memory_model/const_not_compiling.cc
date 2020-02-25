/*! \file const_not_compiling.cc
 * this demonstrates some of the common errors messages with const
 */

// no #include <iostream> here, as we will have errors anyway

int main() {
    const int i_was_not_initalized;
    const int someone_tried_to_change_me = 5;
    someone_tried_to_change_me           = 7;
}