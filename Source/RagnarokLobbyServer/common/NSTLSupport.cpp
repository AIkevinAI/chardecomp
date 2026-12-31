#include <regex>
#include <string>
#include <new>

using namespace std;

// OFFSET: 0x00428DFA
// FUNCTION: fn_01333
// OFFSET: 0x00428E45
// FUNCTION: fn_01334
template<class _BidIt1, class _BidIt2, class _Pr>
_BidIt1 NSTL_Cmp_chrange(_BidIt1 _Begin1, _BidIt1 _End1, _BidIt2 _Begin2, _BidIt2 _End2, _Pr _Pred, bool _Partial) {
  _BidIt1 _Res = _Begin1;
  while (_Begin1 != _End1 && _Begin2 != _End2)
    if (!_Pred(*_Begin1++, *_Begin2++))
      return (_Res);
  return (_Begin2 == _End2 ? _Begin1 : _Partial && _Begin1 == _End1 ? _Begin1 : _Res);
}

template const char* NSTL_Cmp_chrange<const char*, const char*, _Cmp_collate<regex_traits<char> > >(
  const char*, const char*, const char*, const char*, _Cmp_collate<regex_traits<char> >, bool);
template const char* NSTL_Cmp_chrange<const char*, const char*, _Cmp_icase<regex_traits<char> > >(
  const char*, const char*, const char*, const char*, _Cmp_icase<regex_traits<char> >, bool);
template const char* NSTL_Cmp_chrange<const char*, const char*, _Cmp_cs<regex_traits<char> > >(
  const char*, const char*, const char*, const char*, _Cmp_cs<regex_traits<char> >, bool);

struct NSTLRegexTraits {
  /* 0000 */ const collate<char>* _Pcoll;
  /* 0004 */ const ctype<char>* _Pctype;
  /* 0008 */ locale _Loc;
  NSTLRegexTraits();
};

// OFFSET: 0x0042A709
// FUNCTION: fn_01394
NSTLRegexTraits::NSTLRegexTraits() : _Pcoll(0), _Pctype(0) {}

// OFFSET: 0x0042A20C
// FUNCTION: fn_01384
template<class _RxTraits, class _Elem, class _Traits1, class _Alloc1, class _Traits2, class _Alloc2>
basic_string<_Elem, _Traits1, _Alloc1> NSTL_regex_replace(
  const basic_string<_Elem, _Traits1, _Alloc1>& _Str,
  const basic_regex<_Elem, _RxTraits>& _Re,
  const basic_string<_Elem, _Traits2, _Alloc2>& _Fmt,
  regex_constants::match_flag_type _Flgs = regex_constants::match_default) {
  basic_string<_Elem, _Traits1, _Alloc1> _Res;
  regex_replace(back_inserter(_Res), _Str.begin(), _Str.end(), _Re, _Fmt, _Flgs);
  return (_Res);
}

template basic_string<char, char_traits<char>, allocator<char> > NSTL_regex_replace<regex_traits<char>, char, char_traits<char>, allocator<char>, char_traits<char>, allocator<char> >(
  const basic_string<char, char_traits<char>, allocator<char> >&,
  const basic_regex<char, regex_traits<char> >&,
  const basic_string<char, char_traits<char>, allocator<char> >&,
  regex_constants::match_flag_type);
