#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

class Entry {
public:
  Entry();
  ~Entry();
  void display(ofstream &outfile);

  void set_tag(int _tag) { tag = _tag; }
  int get_tag() { return tag; }

  void set_valid(bool _valid) { valid = _valid; }
  bool get_valid() { return valid; }

  void set_ref(int _ref) { ref = _ref; }
  int get_ref() { return ref; }

private:
  bool valid;
  unsigned tag;
  int ref;
};

class Cache {
public:
  Cache(int, int);
  ~Cache();

  void display(ofstream &outfile);

  int get_index(unsigned long addr);
  int get_tag(unsigned long addr);

  unsigned long retrieve_addr(int way, int index);

  bool hit(ofstream &outfile, unsigned long addr);

  void update(ofstream &outfile, unsigned long addr);

private:
  void touch_line(int set_index, int touched_way);

  int assoc;
  unsigned num_entries;
  int num_sets;
  Entry **entries;
};

Entry::Entry() {
  valid = false;
  tag = 0;
  ref = 0;
}

Entry::~Entry() {}

void Entry::display(ofstream &outfile) {
  outfile << valid << " " << tag << " " << ref;
}

Cache::Cache(int total_entries, int associativity) {
  assoc = associativity;
  num_entries = total_entries;
  num_sets = static_cast<int>(num_entries) / assoc;

  entries = new Entry *[assoc];
  for (int way = 0; way < assoc; ++way) {
    entries[way] = new Entry[num_sets];
  }
}

Cache::~Cache() {
  for (int way = 0; way < assoc; ++way) {
    delete[] entries[way];
  }
  delete[] entries;
}

void Cache::display(ofstream &outfile) {
  for (int set_index = 0; set_index < num_sets; ++set_index) {
    outfile << "Set " << set_index << ": ";
    for (int way = 0; way < assoc; ++way) {
      outfile << "[";
      entries[way][set_index].display(outfile);
      outfile << "]";
      if (way + 1 < assoc) {
        outfile << " ";
      }
    }
    outfile << '\n';
  }
}

int Cache::get_index(unsigned long addr) {
  return static_cast<int>(addr % static_cast<unsigned long>(num_sets));
}

int Cache::get_tag(unsigned long addr) {
  return static_cast<int>(addr / static_cast<unsigned long>(num_sets));
}

unsigned long Cache::retrieve_addr(int way, int index) {
  return static_cast<unsigned long>(entries[way][index].get_tag()) *
             static_cast<unsigned long>(num_sets) +
         static_cast<unsigned long>(index);
}

void Cache::touch_line(int set_index, int touched_way) {
  for (int way = 0; way < assoc; ++way) {
    if (!entries[way][set_index].get_valid()) {
      continue;
    }

    if (way == touched_way) {
      entries[way][set_index].set_ref(0);
    } else {
      entries[way][set_index].set_ref(entries[way][set_index].get_ref() + 1);
    }
  }
}

bool Cache::hit(ofstream &outfile, unsigned long addr) {
  int set_index = get_index(addr);
  int tag = get_tag(addr);

  for (int way = 0; way < assoc; ++way) {
    if (entries[way][set_index].get_valid() &&
        entries[way][set_index].get_tag() == tag) {
      touch_line(set_index, way);
      outfile << addr << " : HIT\n";
      return true;
    }
  }

  return false;
}

void Cache::update(ofstream &outfile, unsigned long addr) {
  int set_index = get_index(addr);
  int tag = get_tag(addr);
  int replacement_way = -1;
  int max_ref = -1;

  for (int way = 0; way < assoc; ++way) {
    if (!entries[way][set_index].get_valid()) {
      replacement_way = way;
      break;
    }

    if (entries[way][set_index].get_ref() > max_ref) {
      max_ref = entries[way][set_index].get_ref();
      replacement_way = way;
    }
  }

  entries[replacement_way][set_index].set_valid(true);
  entries[replacement_way][set_index].set_tag(tag);
  touch_line(set_index, replacement_way);

  outfile << addr << " : MISS\n";
}

int main(int argc, char *argv[]) {
  if (argc != 4) {
    cerr << "Usage: " << argv[0]
         << " <num_entries> <associativity> <input_file>\n";
    return 1;
  }

  int num_entries = stoi(argv[1]);
  int associativity = stoi(argv[2]);

  if (num_entries <= 0 || associativity <= 0 ||
      num_entries % associativity != 0) {
    cerr << "num_entries must be positive and divisible by associativity.\n";
    return 1;
  }

  ifstream infile(argv[3]);
  if (!infile.is_open()) {
    cerr << "Unable to open input file.\n";
    return 1;
  }

  ofstream outfile("cache_sim_output");
  if (!outfile.is_open()) {
    cerr << "Unable to open cache_sim_output.\n";
    return 1;
  }

  Cache cache(num_entries, associativity);
  unsigned long addr;

  while (infile >> addr) {
    if (!cache.hit(outfile, addr)) {
      cache.update(outfile, addr);
    }
  }

  return 0;
}
