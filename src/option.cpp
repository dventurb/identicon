#include "option.hpp"

#include <cstring>

int opt_idx = 1; // argv[1]
char *opt_arg = nullptr; // argument of each option

// https://stackoverflow.com/questions/10404448/getopt-h-compiling-linux-c-code-in-windows
int get_option(int argc, char *const *argv, const char *optstring) 
{
  opt_arg = nullptr;

  if (opt_idx >= argc) return -1;

  char *arg = argv[opt_idx];

  if (std::strcmp(arg, "--") == 0) 
  {
    opt_idx++;
    return -1;
  }

  if (arg[0] != '-' || arg[1] == '\0') return -1;

  char option = arg[1]; 
  const char *found = std::strchr(optstring, option);

  if (found == NULL || option ==  ':')
  {
    opt_idx++;
    return '?';
  }

  if (found[1] == ':') 
  {
    if (arg[2] != '\0') opt_arg = &arg[2];
    
    else if (opt_idx + 1 < argc) 
    {
      opt_arg = argv[opt_idx + 1];
      opt_idx++;
    }

    else 
    {
      opt_idx++;
      return '?';
    }
  }

  else if (arg[2] != '\0') 
  {
    opt_idx++;
    return '?';
  }

  opt_idx++;
  return option;
}
