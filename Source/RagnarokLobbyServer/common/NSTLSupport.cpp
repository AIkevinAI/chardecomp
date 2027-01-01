#define _ALLOW_KEYWORD_MACROS
#define private public
#include <regex>
#undef private
#undef _ALLOW_KEYWORD_MACROS
#include <string>
#include <vector>
#include <map>
#include <array>
#include <new>
#include <string.h>

using namespace std;

// OFFSET: 0x0042D49F
// FUNCTION: fn_03483
template <>
bool std::_Parser<const char*, char, std::regex_traits<char> >::_IdentityEscape() {
  if (!(((_L_flags & _L_ident_ECMA) && !_Traits.isctype(_Char, regex_traits<char>::_Ch_alnum) && _Char != '_') ||
        (!(_L_flags & _L_ident_ECMA) &&
         (_Char == '.' || _Char == '[' || _Char == '\\' || _Char == '*' || _Char == '|' || _Char == '^' || _Char == '$')) ||
        ((_L_flags & _L_ident_ERE) &&
         (_Char == '(' || _Char == ')' || _Char == '+' || _Char == '?' || _Char == '{' || _Char == '}')) ||
        ((_L_flags & _L_ident_awk) && (_Char == '"' || _Char == '/')))) {
    return false;
  }
  _Val = _Char;
  _Next();
  return true;
}


// OFFSET: 0x00428DFA
// FUNCTION: fn_01333
// OFFSET: 0x00428E45
// FUNCTION: fn_01334
// OFFSET: 0x00428E84
// FUNCTION: fn_01335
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

// OFFSET: 0x00428ECF
// FUNCTION: fn_01336
template<class _BidIt1, class _BidIt2, class _RxTraits>
_BidIt1 NSTL_Compare(_BidIt1 _Begin1, _BidIt1 _End1, _BidIt2 _Begin2, _BidIt2 _End2, const _RxTraits& _Traits, regex_constants::syntax_option_type _Sflags, bool _Partial) {
  _BidIt1 _Res = _End1;
  if (_Sflags & regex_constants::collate)
    _Res = _Cmp_chrange(_Begin1, _End1, _Begin2, _End2, _Cmp_collate<_RxTraits>(_Traits), _Partial);
  else if (_Sflags & regex_constants::icase)
    _Res = _Cmp_chrange(_Begin1, _End1, _Begin2, _End2, _Cmp_icase<_Regex_traits<char> >(_Traits), _Partial);
  else
    _Res = _Cmp_chrange(_Begin1, _End1, _Begin2, _End2, _Cmp_cs<_RxTraits>(), _Partial);
  return (_Res);
}

template const char* NSTL_Compare<const char*, const char*, regex_traits<char> >(
  const char*, const char*, const char*, const char*, const regex_traits<char>&, regex_constants::syntax_option_type, bool);

// OFFSET: 0x004297A3
// FUNCTION: fn_01352
template<class _BidIt, class _Elem>
_BidIt NSTL_Lookup_coll(_BidIt _First, _BidIt _Last, const _Sequence<_Elem>* _Eq) {
  while (_Eq) {
    for (int _Ix = 0; _Ix < _Eq->_Data._Size(); _Ix += _Eq->_Sz) {
      _BidIt _Res = _First;
      for (size_t _Jx = 0; _Jx < _Eq->_Sz; ++_Jx) {
        if (*_Res++ != *(_Eq->_Data._Str() + _Ix + _Jx))
          break;
      }
      if (_Res == _Last)
        return (_Last);
    }
    _Eq = _Eq->_Next;
  }
  return (_First);
}

template const char* NSTL_Lookup_coll<const char*, char>(const char*, const char*, const _Sequence<char>*);

// OFFSET: 0x004297F0
// FUNCTION: fn_01353
template<class _Elem, class _RxTraits>
bool NSTL_Lookup_equiv(_Elem _Ch, const _Sequence<_Elem>* _Eq, const _RxTraits& _Traits) {
  typename _RxTraits::string_type _Str0;
  typename _RxTraits::string_type _Str1(1, _Ch);
  _Str1 = _Traits.transform_primary(_Str1.begin(), _Str1.end());
  while (_Eq) {
    for (int _Ix = 0; _Ix < _Eq->_Data._Size(); _Ix += _Eq->_Sz) {
      _Str0.assign(_Eq->_Data._Str() + _Ix, _Eq->_Sz);
      _Str0 = _Traits.transform_primary(_Str0.begin(), _Str0.end());
      if (_Str0 == _Str1)
        return (true);
    }
    _Eq = _Eq->_Next;
  }
  return (false);
}

template bool NSTL_Lookup_equiv<char, regex_traits<char> >(char, const _Sequence<char>*, const regex_traits<char>&);

// OFFSET: 0x0042992E
// FUNCTION: fn_01354
template<class _Elem>
bool NSTL_Lookup_range(_Elem _Ch, const _Buf<_Elem>* _Bufptr) {
  for (int _Ix = 0; _Ix < _Bufptr->_Size(); _Ix += 2) {
    if (_Bufptr->_At(_Ix) <= _Ch && _Ch <= _Bufptr->_At(_Ix + 1))
      return (true);
  }
  return (false);
}

template bool NSTL_Lookup_range<char>(char, const _Buf<char>*);

// OFFSET: 0x00429D6B
// FUNCTION: fn_01361
template<class _InIt1, class _InIt2, class _Pr>
bool NSTL_Same(_InIt1 _First1, _InIt1 _Last1, _InIt2 _First2, _InIt2 _Last2, _Pr _Pred) {
  while (_First1 != _Last1 && _First2 != _Last2)
    if (!_Pred(*_First1++, *_First2++))
      return (false);
  return (_First1 == _Last1 && _First2 == _Last2);
}

template bool NSTL_Same<const char*, const char*, _Cmp_icase<_Regex_traits<char> > >(
  const char*, const char*, const char*, const char*, _Cmp_icase<_Regex_traits<char> >);

// OFFSET: 0x00428F72
// FUNCTION: fn_01338
template<class _InIt, class _OutIt>
_OutIt NSTL_Copy_backward_scalar(_InIt _First, _InIt _Last, _OutIt _Dest, _Scalar_ptr_iterator_tag) {
  ptrdiff_t _Count = _Last - _First;
  memmove(&*_Dest - _Count, &*_First, _Count * sizeof(*_First));
  return (_Dest - _Count);
}

template unsigned int* NSTL_Copy_backward_scalar<unsigned int*, unsigned int*>(
  unsigned int*, unsigned int*, unsigned int*, _Scalar_ptr_iterator_tag);

// OFFSET: 0x00428FBE
// FUNCTION: fn_01340
template<class _BidIt1, class _BidIt2>
_BidIt2 NSTL_Copy_backward_nonscalar(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest, _Nonscalar_ptr_iterator_tag) {
  while (_First != _Last)
    *--_Dest = *--_Last;
  return (_Dest);
}

template _Vb_iterator<_Wrap_alloc<allocator<unsigned int> > > NSTL_Copy_backward_nonscalar<
  _Vb_iterator<_Wrap_alloc<allocator<unsigned int> > >,
  _Vb_iterator<_Wrap_alloc<allocator<unsigned int> > > >(
  _Vb_iterator<_Wrap_alloc<allocator<unsigned int> > >,
  _Vb_iterator<_Wrap_alloc<allocator<unsigned int> > >,
  _Vb_iterator<_Wrap_alloc<allocator<unsigned int> > >, _Nonscalar_ptr_iterator_tag);

// OFFSET: 0x0042901D
// FUNCTION: fn_01341
// OFFSET: 0x00429ACF
// FUNCTION: fn_01357
template<class _InIt, class _OutIt>
_OutIt NSTL_Move_nonscalar(_InIt _First, _InIt _Last, _OutIt _Dest, _Nonscalar_ptr_iterator_tag) {
  for (; _First != _Last; ++_Dest, ++_First)
    *_Dest = move(*_First);
  return (_Dest);
}

template _Loop_vals_t* NSTL_Move_nonscalar<_Loop_vals_t*, _Loop_vals_t*>(
  _Loop_vals_t*, _Loop_vals_t*, _Loop_vals_t*, _Nonscalar_ptr_iterator_tag);
template sub_match<const char*>* NSTL_Move_nonscalar<sub_match<const char*>*, sub_match<const char*>*>(
  sub_match<const char*>*, sub_match<const char*>*, sub_match<const char*>*, _Nonscalar_ptr_iterator_tag);

// OFFSET: 0x004290E5
// FUNCTION: fn_01344
template<class _FwdIt, class _Ty>
void NSTL_Fill(_FwdIt _First, _FwdIt _Last, const _Ty& _Val) {
  for (; _First != _Last; ++_First)
    *_First = _Val;
}

template void NSTL_Fill<_Vb_iterator<_Wrap_alloc<allocator<unsigned int> > >, bool>(
  _Vb_iterator<_Wrap_alloc<allocator<unsigned int> > >,
  _Vb_iterator<_Wrap_alloc<allocator<unsigned int> > >, const bool&);

typedef _Vb_iterator<_Wrap_alloc<allocator<unsigned int> > > NSTLVbIter;
typedef _Tgt_state_t<const char*>::_Grp_t NSTLGrp;

// OFFSET: 0x00429069
// FUNCTION: fn_01343
template<class _InIt, class _OutIt>
_OutIt NSTL_Copy_impl_nonscalar(_InIt _First, _InIt _Last, _OutIt _Dest, _Nonscalar_ptr_iterator_tag) {
  for (; _First != _Last; ++_Dest, ++_First)
    *_Dest = *_First;
  return (_Dest);
}

template NSTLVbIter NSTL_Copy_impl_nonscalar<NSTLVbIter, NSTLVbIter>(
  NSTLVbIter, NSTLVbIter, NSTLVbIter, _Nonscalar_ptr_iterator_tag);

// OFFSET: 0x00428F96
// FUNCTION: fn_01339
template<class _BidIt1, class _BidIt2>
_BidIt2 NSTL_Copy_backward_wrap(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest) {
  return NSTL_Copy_backward_nonscalar(_First, _Last, _Dest, _Ptr_cat(_First, _Dest));
}

template NSTLVbIter NSTL_Copy_backward_wrap<NSTLVbIter, NSTLVbIter>(NSTLVbIter, NSTLVbIter, NSTLVbIter);

// OFFSET: 0x00429041
// FUNCTION: fn_01342
template<class _BidIt1, class _BidIt2>
_BidIt2 NSTL_Copy_impl_wrap(_BidIt1 _First, _BidIt1 _Last, _BidIt2 _Dest) {
  return NSTL_Copy_impl_nonscalar(_First, _Last, _Dest, _Ptr_cat(_First, _Dest));
}

template NSTLVbIter NSTL_Copy_impl_wrap<NSTLVbIter, NSTLVbIter>(NSTLVbIter, NSTLVbIter, NSTLVbIter);

// OFFSET: 0x00429E56
// FUNCTION: fn_01367
template<class _InIt, class _FwdIt, class _Alloc>
_FwdIt NSTL_Uninit_copy_u(_InIt _First, _InIt _Last, _FwdIt _Dest, _Wrap_alloc<_Alloc>& _Al, _Nonscalar_ptr_iterator_tag) {
  _FwdIt _Next = _Dest;
  _TRY_BEGIN
  for (; _First != _Last; ++_Dest, ++_First)
    _Al.construct(_Dest, *_First);
  _CATCH_ALL
  for (; _Next != _Dest; ++_Next)
    _Al.destroy(_Next);
  _RERAISE;
  _CATCH_END
  return (_Dest);
}

template unsigned int* NSTL_Uninit_copy_u<_Vector_const_iterator<_Vector_val<_Simple_types<unsigned int> > >, unsigned int*, allocator<unsigned int> >(
  _Vector_const_iterator<_Vector_val<_Simple_types<unsigned int> > >,
  _Vector_const_iterator<_Vector_val<_Simple_types<unsigned int> > >,
  unsigned int*, _Wrap_alloc<allocator<unsigned int> >&, _Nonscalar_ptr_iterator_tag);

// OFFSET: 0x00429EA0
// FUNCTION: fn_01368
template<class _InIt, class _FwdIt, class _Alloc>
_FwdIt NSTL_Uninit_copy_g(_InIt _First, _InIt _Last, _FwdIt _Dest, _Wrap_alloc<_Alloc>& _Al, _Nonscalar_ptr_iterator_tag) {
  _FwdIt _Next = _Dest;
  _TRY_BEGIN
  for (; _First != _Last; ++_Dest, ++_First)
    _Al.construct(_Dest, *_First);
  _CATCH_ALL
  for (; _Next != _Dest; ++_Next)
    _Al.destroy(_Next);
  _RERAISE;
  _CATCH_END
  return (_Dest);
}

template NSTLGrp* NSTL_Uninit_copy_g<_Vector_const_iterator<_Vector_val<_Simple_types<NSTLGrp> > >, NSTLGrp*, allocator<NSTLGrp> >(
  _Vector_const_iterator<_Vector_val<_Simple_types<NSTLGrp> > >,
  _Vector_const_iterator<_Vector_val<_Simple_types<NSTLGrp> > >,
  NSTLGrp*, _Wrap_alloc<allocator<NSTLGrp> >&, _Nonscalar_ptr_iterator_tag);

// OFFSET: 0x00429EEC
// FUNCTION: fn_01369
template<class _FwdIt, class _Diff, class _Alloc, class _Valty>
void NSTL_Uninit_def_fill_n_l(_FwdIt _First, _Diff _Count, _Wrap_alloc<_Alloc>& _Al, _Valty*, _Nonscalar_ptr_iterator_tag) {
  _FwdIt _Next = _First;
  _TRY_BEGIN
  for (; 0 < _Count; --_Count, ++_First)
    _Al.construct(_First);
  _CATCH_ALL
  for (; _Next != _First; ++_Next)
    _Al.destroy(_Next);
  _RERAISE;
  _CATCH_END
}

template void NSTL_Uninit_def_fill_n_l<_Loop_vals_t*, unsigned int, allocator<_Loop_vals_t>, _Loop_vals_t>(
  _Loop_vals_t*, unsigned int, _Wrap_alloc<allocator<_Loop_vals_t> >&, _Loop_vals_t*, _Nonscalar_ptr_iterator_tag);

// OFFSET: 0x00429F30
// FUNCTION: fn_01370
template<class _FwdIt, class _Diff, class _Alloc, class _Valty>
void NSTL_Uninit_def_fill_n_s(_FwdIt _First, _Diff _Count, _Wrap_alloc<_Alloc>& _Al, _Valty*, _Nonscalar_ptr_iterator_tag) {
  _FwdIt _Next = _First;
  _TRY_BEGIN
  for (; 0 < _Count; --_Count, ++_First)
    _Al.construct(_First);
  _CATCH_ALL
  for (; _Next != _First; ++_Next)
    _Al.destroy(_Next);
  _RERAISE;
  _CATCH_END
}

template void NSTL_Uninit_def_fill_n_s<sub_match<const char*>*, unsigned int, allocator<sub_match<const char*> >, sub_match<const char*> >(
  sub_match<const char*>*, unsigned int, _Wrap_alloc<allocator<sub_match<const char*> > >&, sub_match<const char*>*, _Nonscalar_ptr_iterator_tag);

// OFFSET: 0x00429F73
// FUNCTION: fn_01371
template<class _InIt, class _FwdIt, class _Alloc, class _Valty>
_FwdIt NSTL_Uninit_move_l(_InIt _First, _InIt _Last, _FwdIt _Dest, _Wrap_alloc<_Alloc>& _Al, _Valty*, _Nonscalar_ptr_iterator_tag) {
  _FwdIt _Next = _Dest;
  _TRY_BEGIN
  for (; _First != _Last; ++_Dest, ++_First)
    _Al.construct(_Dest, (_Valty&&)*_First);
  _CATCH_ALL
  for (; _Next != _Dest; ++_Next)
    _Al.destroy(_Next);
  _RERAISE;
  _CATCH_END
  return (_Dest);
}

template _Loop_vals_t* NSTL_Uninit_move_l<_Loop_vals_t*, _Loop_vals_t*, allocator<_Loop_vals_t>, _Loop_vals_t>(
  _Loop_vals_t*, _Loop_vals_t*, _Loop_vals_t*, _Wrap_alloc<allocator<_Loop_vals_t> >&, _Loop_vals_t*, _Nonscalar_ptr_iterator_tag);

// OFFSET: 0x00429FBC
// FUNCTION: fn_01372
template<class _InIt, class _FwdIt, class _Alloc, class _Valty>
_FwdIt NSTL_Uninit_move_s(_InIt _First, _InIt _Last, _FwdIt _Dest, _Wrap_alloc<_Alloc>& _Al, _Valty*, _Nonscalar_ptr_iterator_tag) {
  _FwdIt _Next = _Dest;
  _TRY_BEGIN
  for (; _First != _Last; ++_Dest, ++_First)
    _Al.construct(_Dest, (_Valty&&)*_First);
  _CATCH_ALL
  for (; _Next != _Dest; ++_Next)
    _Al.destroy(_Next);
  _RERAISE;
  _CATCH_END
  return (_Dest);
}

template sub_match<const char*>* NSTL_Uninit_move_s<sub_match<const char*>*, sub_match<const char*>*, allocator<sub_match<const char*> >, sub_match<const char*> >(
  sub_match<const char*>*, sub_match<const char*>*, sub_match<const char*>*, _Wrap_alloc<allocator<sub_match<const char*> > >&, sub_match<const char*>*, _Nonscalar_ptr_iterator_tag);

// OFFSET: 0x0042A005
// FUNCTION: fn_01373
template<class _FwdIt, class _Diff, class _Alloc>
void NSTL_Uninitialized_default_fill_n_l(_FwdIt _First, _Diff _Count, _Alloc& _Al) {
  NSTL_Uninit_def_fill_n_l(_First, _Count, _Al, _Val_type(_First), _Ptr_cat(_First, _First));
}

template void NSTL_Uninitialized_default_fill_n_l<_Loop_vals_t*, unsigned int, _Wrap_alloc<allocator<_Loop_vals_t> > >(
  _Loop_vals_t*, unsigned int, _Wrap_alloc<allocator<_Loop_vals_t> >&);

// OFFSET: 0x0042A021
// FUNCTION: fn_01374
template<class _FwdIt, class _Diff, class _Alloc>
void NSTL_Uninitialized_default_fill_n_s(_FwdIt _First, _Diff _Count, _Alloc& _Al) {
  NSTL_Uninit_def_fill_n_s(_First, _Count, _Al, _Val_type(_First), _Ptr_cat(_First, _First));
}

template void NSTL_Uninitialized_default_fill_n_s<sub_match<const char*>*, unsigned int, _Wrap_alloc<allocator<sub_match<const char*> > > >(
  sub_match<const char*>*, unsigned int, _Wrap_alloc<allocator<sub_match<const char*> > >&);

typedef back_insert_iterator<basic_string<char> > NSTLBackInsert;

// OFFSET: 0x0042916C
// FUNCTION: fn_01346
template<class _BidIt, class _Alloc, class _InIt, class _OutIt>
_OutIt NSTL_Format_default(const match_results<_BidIt, _Alloc>& _Match, _OutIt _Out, _InIt _First, _InIt _Last, regex_constants::match_flag_type) {
  while (_First != _Last) {
    if (*_First != '$')
      *_Out++ = *_First++;
    else if (++_First == _Last)
      break;
    else if (*_First == '$') {
      *_Out++ = '$';
      ++_First;
    } else if (*_First == '`') {
      _Out = _Copy_impl(_Match.prefix().first, _Match.prefix().second, _Out);
      ++_First;
    } else if (*_First == '\'') {
      _Out = _Copy_impl(_Match.suffix().first, _Match.suffix().second, _Out);
      ++_First;
    } else {
      int capture = -1;
      if (*_First == '&') {
        capture = 0;
        ++_First;
      } else if ('0' <= *_First && *_First <= '9') {
        capture = *_First++ - '0';
        if (_First != _Last && '0' <= *_First && *_First <= '9') {
          capture = 10 * capture + (*_First++ - '0');
        }
      } else {
        *_Out++ = '$';
        *_Out++ = *_First++;
      }
      if (0 <= capture && capture < static_cast<int>(_Match.size()))
        _Out = _Copy_impl(_Match._At(capture).first, _Match._At(capture).second, _Out);
    }
  }
  return (_Out);
}

template NSTLBackInsert NSTL_Format_default<const char*, allocator<sub_match<const char*> >, const char*, NSTLBackInsert>(
  const match_results<const char*, allocator<sub_match<const char*> > >&, NSTLBackInsert, const char*, const char*, regex_constants::match_flag_type);

// OFFSET: 0x004292C8
// FUNCTION: fn_01347
template<class _BidIt, class _Alloc, class _InIt, class _OutIt>
_OutIt NSTL_Format_sed(const match_results<_BidIt, _Alloc>& _Match, _OutIt _Out, _InIt _First, _InIt _Last, regex_constants::match_flag_type) {
  while (_First != _Last) {
    if (*_First == '&') {
      _Out = _Copy_impl(_Match._At(0).first, _Match._At(0).second, _Out);
      ++_First;
    } else if (*_First != '\\')
      *_Out++ = *_First++;
    else if (++_First == _Last)
      break;
    else if ('0' <= *_First && *_First <= '9') {
      const int capture = *_First++ - '0';
      _Out = _Copy_impl(_Match._At(capture).first, _Match._At(capture).second, _Out);
    } else
      *_Out++ = *_First++;
  }
  return (_Out);
}

template NSTLBackInsert NSTL_Format_sed<const char*, allocator<sub_match<const char*> >, const char*, NSTLBackInsert>(
  const match_results<const char*, allocator<sub_match<const char*> > >&, NSTLBackInsert, const char*, const char*, regex_constants::match_flag_type);

struct NSTLMatchResults {
  NSTLBackInsert Format(NSTLBackInsert _Out, const char* _First, const char* _Last, regex_constants::match_flag_type _Flags);
};

// OFFSET: 0x00429131
// FUNCTION: fn_01345
NSTLBackInsert NSTLMatchResults::Format(NSTLBackInsert _Out, const char* _First, const char* _Last, regex_constants::match_flag_type _Flags) {
  return (_Flags & regex_constants::format_sed
    ? NSTL_Format_sed(*reinterpret_cast<const match_results<const char*, allocator<sub_match<const char*> > >*>(this), _Out, _First, _Last, _Flags)
    : NSTL_Format_default(*reinterpret_cast<const match_results<const char*, allocator<sub_match<const char*> > >*>(this), _Out, _First, _Last, _Flags));
}

// OFFSET: 0x00429AF9
// FUNCTION: fn_01358
template<class _OutIt, class _BidIt, class _RxTraits, class _Elem, class _Traits, class _Alloc>
_OutIt NSTL_Regex_replace(_OutIt _Result, _BidIt _First, _BidIt _Last, const basic_regex<_Elem, _RxTraits>& _Re, const basic_string<_Elem, _Traits, _Alloc>& _Fmt, regex_constants::match_flag_type _Flgs) {
  match_results<_BidIt> _Matches;
  _BidIt _Pos = _First;
  regex_constants::match_flag_type _Flags = _Flgs;
  regex_constants::match_flag_type _Not_null = regex_constants::match_default;
  while (regex_search(_Pos, _Last, _Matches, _Re, _Flags | _Not_null)) {
    if (!(_Flgs & regex_constants::format_no_copy))
      _Result = _Copy_impl(_Matches.prefix().first, _Matches.prefix().second, _Result);
    _Result = _Matches._Format(_Result, _Unchecked(_Fmt.begin()), _Unchecked(_Fmt.end()), _Flags);
    _Pos = _Matches[0].second;
    if (_Pos == _Last || (_Flgs & regex_constants::format_first_only))
      break;
    if (_Matches[0].first == _Matches[0].second)
      _Not_null = regex_constants::_Match_not_null;
    else {
      _Not_null = regex_constants::match_default;
      _Flags |= regex_constants::match_prev_avail;
    }
  }
  return (_Flgs & regex_constants::format_no_copy ? _Result : _Copy_impl(_Pos, _Last, _Result));
}

template NSTLBackInsert NSTL_Regex_replace<NSTLBackInsert, const char*, regex_traits<char>, char, char_traits<char>, allocator<char> >(
  NSTLBackInsert, const char*, const char*, const regex&, const string&, regex_constants::match_flag_type);

// OFFSET: 0x00429C38
// FUNCTION: fn_01359
template<class _BidIt, class _Alloc, class _Elem, class _RxTraits, class _It>
bool NSTL_Regex_search(_It _First, _It _Last, match_results<_BidIt, _Alloc>* _Matches, const basic_regex<_Elem, _RxTraits>& _Re, regex_constants::match_flag_type _Flgs, _It _Org) {
  if (_Re._Empty())
    return (false);
  bool _Found = false;
  const _It _Begin = _First;
  _Matcher<_BidIt, _Elem, _RxTraits, _It> _Mx(_First, _Last, _Re._Get_traits(), _Re._Get(), _Re.mark_count() + 1, _Re.flags(), _Flgs);
  if (_Mx._Match(_Matches, false))
    _Found = true;
  else if (_First != _Last && !(_Flgs & regex_constants::match_continuous)) {
    _Mx._Setf(regex_constants::match_prev_avail);
    _Mx._Clearf(regex_constants::_Match_not_null);
    while ((_First = _Mx._Skip(++_First, _Last)) != _Last)
      if (_Mx._Match(_First, _Matches, false)) {
        _Found = true;
        break;
      }
    if (!_Found && _Mx._Match(_Last, _Matches, false))
      _Found = true;
  }
  if (_Found && _Matches != nullptr) {
    _Matches->_Org = _Org;
    _Matches->_Pfx().first = _Begin;
  }
  return (_Found);
}

template bool NSTL_Regex_search<const char*, allocator<sub_match<const char*> >, char, regex_traits<char>, const char*>(
  const char*, const char*, match_results<const char*, allocator<sub_match<const char*> > >*, const regex&, regex_constants::match_flag_type, const char*);

// OFFSET: 0x0042A1E1
// FUNCTION: fn_01383
template<class _OutIt, class _BidIt, class _RxTraits, class _Elem, class _Traits, class _Alloc>
_OutIt NSTL_regex_replace_iter(_OutIt _Result, _BidIt _First, _BidIt _Last, const basic_regex<_Elem, _RxTraits>& _Re, const basic_string<_Elem, _Traits, _Alloc>& _Fmt, regex_constants::match_flag_type _Flgs = regex_constants::match_default) {
  return (_Rechecked(_Result,
    NSTL_Regex_replace(_Unchecked(_Result),
      _Unchecked(_First), _Unchecked(_Last),
      _Re, _Fmt, _Flgs)));
}

template NSTLBackInsert NSTL_regex_replace_iter<NSTLBackInsert, _String_const_iterator<_String_val<_Simple_types<char> > >, regex_traits<char>, char, char_traits<char>, allocator<char> >(
  NSTLBackInsert, _String_const_iterator<_String_val<_Simple_types<char> > >, _String_const_iterator<_String_val<_Simple_types<char> > >, const regex&, const string&, regex_constants::match_flag_type);

// OFFSET: 0x0042A20C
// FUNCTION: fn_01384
template<class _RxTraits, class _Elem, class _Traits1, class _Alloc1, class _Traits2, class _Alloc2>
basic_string<_Elem, _Traits1, _Alloc1> NSTL_regex_replace(
  const basic_string<_Elem, _Traits1, _Alloc1>& _Str,
  const basic_regex<_Elem, _RxTraits>& _Re,
  const basic_string<_Elem, _Traits2, _Alloc2>& _Fmt,
  regex_constants::match_flag_type _Flgs = regex_constants::match_default) {
  basic_string<_Elem, _Traits1, _Alloc1> _Res;
  NSTL_regex_replace_iter(back_inserter(_Res), _Str.begin(), _Str.end(), _Re, _Fmt, _Flgs);
  return (_Res);
}

template basic_string<char, char_traits<char>, allocator<char> > NSTL_regex_replace<regex_traits<char>, char, char_traits<char>, allocator<char>, char_traits<char>, allocator<char> >(
  const basic_string<char, char_traits<char>, allocator<char> >&,
  const basic_regex<char, regex_traits<char> >&,
  const basic_string<char, char_traits<char>, allocator<char> >&,
  regex_constants::match_flag_type);

// OFFSET: 0x0042A0BE
// FUNCTION: fn_01378
template<class _InIt, class _OutIt>
_OutIt NSTL_copy1(_InIt firstBit, _InIt lastBit, _OutIt destination) {
  return _Rechecked(destination,
    _Copy_impl(_Unchecked(firstBit), _Unchecked(lastBit), _Unchecked(destination)));
}

template NSTLVbIter NSTL_copy1<NSTLVbIter, NSTLVbIter>(NSTLVbIter, NSTLVbIter, NSTLVbIter);

// OFFSET: 0x0042A0F2
// FUNCTION: fn_01379
template<class _InIt, class _OutIt>
_OutIt NSTL_copy2(_InIt firstBit, _InIt lastBit, _OutIt destination) {
  return _Rechecked(destination,
    _Copy_impl(_Unchecked(firstBit), _Unchecked(lastBit), _Unchecked(destination)));
}

template NSTLVbIter NSTL_copy2<NSTLVbIter, NSTLVbIter>(NSTLVbIter, NSTLVbIter, NSTLVbIter);

// OFFSET: 0x0042A126
// FUNCTION: fn_01380
template<class _FwdIt, class _Ty>
void NSTL_fill(_FwdIt _First, _FwdIt _Last, const _Ty& _Val) {
  const auto firstBit = _Unchecked(_First);
  const auto lastBit = _Unchecked(_Last);
  _Fill(firstBit, lastBit, _Val);
}

template void NSTL_fill<NSTLVbIter, bool>(NSTLVbIter, NSTLVbIter, const bool&);

// OFFSET: 0x0042A3E2
// FUNCTION: fn_01387
template<class _Facet>
const _Facet& NSTL_use_facet(const locale& _Loc) {
  _BEGIN_LOCK(_LOCK_LOCALE)
  const locale::facet* _Psave = _Facetptr<_Facet>::_Psave;
  size_t _Id = _Facet::id;
  const locale::facet* _Pf = _Loc._Getfacet(_Id);
  if (_Pf != 0)
    ;
  else if (_Psave != 0)
    _Pf = _Psave;
  else if (_Facet::_Getcat(&_Psave, &_Loc) == (size_t)(-1))
    _THROW_NCEE(_XSTD bad_cast, _EMPTY_ARGUMENT);
  else {
    _Pf = _Psave;
    _Facetptr<_Facet>::_Psave = _Psave;
    locale::facet* _Pfmod = (_Facet*)_Psave;
    _Pfmod->_Incref();
    _Facet_Register(_Pfmod);
  }
  return ((const _Facet&)(*_Pf));
  _END_LOCK()
}

template const collate<char>& NSTL_use_facet<collate<char> >(const locale&);

struct NSTLMapCtor : _Tree<_Tmap_traits<int, array<char, 2048>, less<int>, allocator<pair<const int, array<char, 2048> > >, false> > {
  NSTLMapCtor();
};

// OFFSET: 0x0042A8C7
// FUNCTION: fn_01401
NSTLMapCtor::NSTLMapCtor()
  : _Tree<_Tmap_traits<int, array<char, 2048>, less<int>, allocator<pair<const int, array<char, 2048> > >, false> >(
      less<int>(), allocator<pair<const int, array<char, 2048> > >()) {}

struct NSTLVbVal {
  /* 0000 */ std::vector<unsigned int> _Myvec;
  /* 000C */ unsigned int _Mysize;
  NSTLVbVal(const NSTLVbVal& _Right);
  NSTLVbVal(unsigned int _Count, const bool& _Val, const allocator<unsigned int>& _Al);
};

// OFFSET: 0x0042A7A7
// FUNCTION: fn_01397
NSTLVbVal::NSTLVbVal(const NSTLVbVal& source)
  : _Myvec(source._Myvec), _Mysize(source._Mysize) {}

// OFFSET: 0x0042A7D9
// FUNCTION: fn_01398
NSTLVbVal::NSTLVbVal(unsigned int _Count, const bool& _Val, const allocator<unsigned int>& _Al)
  : _Myvec((_Count + 31) >> 5, _Val ? 0xFFFFFFFFu : 0, _Al), _Mysize(0) {}

struct NSTLBtState {
  /* 0000 */ const char* _Ptr;
  /* 0004 */ std::vector<bool> _Vb;
  // INLINED
  NSTLBtState() {}
  NSTLBtState(const NSTLBtState& _Right);
};

// OFFSET: 0x0042A47F
// FUNCTION: fn_01388
NSTLBtState::NSTLBtState(const NSTLBtState& _Right) : _Ptr(_Right._Ptr), _Vb(_Right._Vb) {}

struct NSTLTgtState : NSTLBtState {
  /* 0014 */ std::vector<NSTLGrp> _Loop;
  NSTLTgtState();
  NSTLTgtState(const NSTLTgtState& _Right);
};

// OFFSET: 0x0042A770
// FUNCTION: fn_01396
NSTLTgtState::NSTLTgtState() : _Loop() {}

// OFFSET: 0x0042A738
// FUNCTION: fn_01395
NSTLTgtState::NSTLTgtState(const NSTLTgtState& _Right) : NSTLBtState(_Right), _Loop(_Right._Loop) {}

struct NSTLBuilder {
  _Root_node* _Root;
  _Node_base* _Current;
  regex_constants::syntax_option_type _Flags;
  const regex_traits<char>& _Traits;
  const int _Bmax;
  const int _Tmax;
  NSTLBuilder(const regex_traits<char>& _Tr, regex_constants::syntax_option_type _Fx);
};

// OFFSET: 0x0042A4B4
// FUNCTION: fn_01389
NSTLBuilder::NSTLBuilder(const regex_traits<char>& _Tr, regex_constants::syntax_option_type _Fx)
  : _Root(new _Root_node),
    _Current(_Root),
    _Flags(_Fx),
    _Traits(_Tr),
    _Bmax((_Flags & regex_constants::collate) != 0 ? 0 : _Bmp_max),
    _Tmax((_Flags & regex_constants::collate) != 0 ? 0 : _ARRAY_THRESHOLD) {}

struct NSTLBasicRegex {
  /* 0000 */ _Root_node* _Rep;
  /* 0004 */ regex_traits<char> _Traits;
  NSTLBasicRegex(const char* _Ptr, regex_constants::syntax_option_type _Flags = regex_constants::ECMAScript);
  void Reset(const char* _First, const char* _Last, regex_constants::syntax_option_type _Flags, forward_iterator_tag);
};

// OFFSET: 0x00429D16
// FUNCTION: fn_01360
void NSTLBasicRegex::Reset(const char* _First, const char* _Last, regex_constants::syntax_option_type _Flags, forward_iterator_tag) {
  static_assert(sizeof(NSTLBasicRegex) == sizeof(std::regex), "");
  static_assert(offsetof(NSTLBasicRegex, _Rep) == offsetof(std::regex, _Rep), "");
  static_assert(offsetof(NSTLBasicRegex, _Traits) == offsetof(std::regex, _Traits), "");

  _Parser<const char*, char, regex_traits<char> > _Prs(_Traits, _First, _Last, _Flags);
  reinterpret_cast<std::regex*>(this)->_Reset(_Prs._Compile());
}

// OFFSET: 0x0042A829
// FUNCTION: fn_01399
NSTLBasicRegex::NSTLBasicRegex(const char* _Ptr, regex_constants::syntax_option_type _Flags) : _Rep(0) {
  Reset(_Ptr, _Ptr + regex_traits<char>::length(_Ptr), _Flags, random_access_iterator_tag());
}

struct NSTLNodeBase {
  // INLINED
  virtual ~NSTLNodeBase() {}
  NSTLNodeBase(int _K, int _F) : _Kind(_K), _Flags(_F), _Next(0), _Prev(0) {}
  /* 0004 */ int _Kind;
  /* 0008 */ int _Flags;
  /* 000C */ NSTLNodeBase* _Next;
  /* 0010 */ NSTLNodeBase* _Prev;
};

struct NSTLNodeClass : NSTLNodeBase {
  NSTLNodeClass(int _Ty, int _Fl);
  /* 0014 */ void* _Coll;
  /* 0018 */ void* _Small;
  /* 001C */ void* _Large;
  /* 0020 */ void* _Ranges;
  /* 0024 */ unsigned short _Classes;
  /* 0028 */ void* _Equiv;
};

// OFFSET: 0x0042A5A3
// FUNCTION: fn_01391
NSTLNodeClass::NSTLNodeClass(int _Ty, int _Fl)
  : NSTLNodeBase(_Ty, _Fl), _Coll(nullptr), _Small(nullptr), _Large(nullptr), _Ranges(nullptr), _Classes(0), _Equiv(nullptr) {}

struct NSTLNodeStr : NSTLNodeBase {
  NSTLNodeStr(int _Fl);
  /* 0014 */ _Buf<char> _Data;
};

// OFFSET: 0x0042A5F8
// FUNCTION: fn_01392
NSTLNodeStr::NSTLNodeStr(int _Fl) : NSTLNodeBase(6, _Fl), _Data() {}

struct NSTLMapAlloc {
  template<class _Uty, class _Other>
  void Construct(_Uty* _Ptr, _Other&& _Val);
};

// OFFSET: 0x0042A03D
// FUNCTION: fn_01375
template<class _Uty, class _Other>
void NSTLMapAlloc::Construct(_Uty* _Ptr, _Other&& _Val) {
  ::new ((void*)_Ptr) _Uty(forward<_Other>(_Val));
}

template void NSTLMapAlloc::Construct<pair<const int, array<char, 2048> >, pair<int, array<char, 2048> > >(
  pair<const int, array<char, 2048> >*, pair<int, array<char, 2048> >&&);

struct NSTLSubAlloc {
  template<class _Uty, class _Other>
  void Construct(_Uty* _Ptr, _Other&& _Val);
};

// OFFSET: 0x0042A092
// FUNCTION: fn_01377
template<class _Uty, class _Other>
void NSTLSubAlloc::Construct(_Uty* _Ptr, _Other&& _Val) {
  ::new ((void*)_Ptr) _Uty(forward<_Other>(_Val));
}

template void NSTLSubAlloc::Construct<sub_match<const char*>, sub_match<const char*> >(
  sub_match<const char*>*, sub_match<const char*>&&);

struct NSTLRegexTraitsOps : _Regex_traits<char> {
  char_class_type Lookup(const char* _First, const char* _Last, bool _Icase) const;
  basic_string<char> TransformPtr(const char* _First, const char* _Last) const;
  basic_string<char> TransformIter(_String_iterator<_String_val<_Simple_types<char> > > _First, _String_iterator<_String_val<_Simple_types<char> > > _Last) const;
};

// OFFSET: 0x0042A16E
// FUNCTION: fn_01382
NSTLRegexTraitsOps::char_class_type NSTLRegexTraitsOps::Lookup(const char* _First, const char* _Last, bool _Icase) const {
  int _Ix = 0;
  for (; _Regex_traits<char>::_Names[_Ix]._Ptr; ++_Ix)
    if (NSTL_Same(_First, _Last,
        _Regex_traits<char>::_Names[_Ix]._Ptr,
        _Regex_traits<char>::_Names[_Ix]._Ptr + _Regex_traits<char>::_Names[_Ix]._Len,
        _Cmp_icase<_Regex_traits<char> >(*this)))
      break;
  char_class_type _Mask = (char_class_type)0;
  if (_Regex_traits<char>::_Names[_Ix]._Ptr != 0)
    _Mask = _Regex_traits<char>::_Names[_Ix]._Ctype;
  if (_Icase && (_Mask & (_Ch_lower | _Ch_upper)))
    _Mask |= _Ch_lower | _Ch_upper;
  return _Mask;
}

// OFFSET: 0x0042A275
// FUNCTION: fn_01385
basic_string<char> NSTLRegexTraitsOps::TransformPtr(const char* _First, const char* _Last) const {
  basic_string<char> _Res;
  if (_First != _Last) {
    vector<char> _Temp(_First, _Last);
    _Getctype()->tolower(&*_Temp.begin(), &*_Temp.begin() + _Temp.size());
    _Res = _Getcoll()->transform(&*_Temp.begin(), &*_Temp.begin() + _Temp.size());
  }
  return _Res;
}

// OFFSET: 0x0042A329
// FUNCTION: fn_01386
basic_string<char> NSTLRegexTraitsOps::TransformIter(_String_iterator<_String_val<_Simple_types<char> > > _First, _String_iterator<_String_val<_Simple_types<char> > > _Last) const {
  basic_string<char> _Res;
  if (_First != _Last) {
    vector<char> _Temp(_First, _Last);
    _Getctype()->tolower(&*_Temp.begin(), &*_Temp.begin() + _Temp.size());
    _Res = _Getcoll()->transform(&*_Temp.begin(), &*_Temp.begin() + _Temp.size());
  }
  return _Res;
}

typedef pair<const int, array<char, 2048> > NSTLMapPair;
typedef _Tree_buy<NSTLMapPair, allocator<NSTLMapPair> >::_Nodeptr NSTLMapNodePtr;

struct NSTLTreeBuy : _Tree_buy<NSTLMapPair, allocator<NSTLMapPair> > {
  NSTLMapNodePtr Buy(pair<int, array<char, 2048> >&& _Val);
};

// OFFSET: 0x00428DAB
// FUNCTION: fn_01332
NSTLMapNodePtr NSTLTreeBuy::Buy(pair<int, array<char, 2048> >&& _Val) {
  const NSTLMapNodePtr _Pnode = this->_Buynode0();
  this->_Color(_Pnode) = this->_Red;
  this->_Isnil(_Pnode) = false;
  _TRY_BEGIN
  this->_Getal().construct(_STD addressof(this->_Myval(_Pnode)),
    _STD forward<pair<int, array<char, 2048> > >(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

struct NSTLVectorLoop : vector<_Loop_vals_t> {
  _Loop_vals_t* Ucopy(_Loop_vals_t* _First, _Loop_vals_t* _Last, _Loop_vals_t* _Ptr);
  _Loop_vals_t* Umove(_Loop_vals_t* _First, _Loop_vals_t* _Last, _Loop_vals_t* _Ptr);
};

// OFFSET: 0x00429DB2
// FUNCTION: fn_01362
_Loop_vals_t* NSTLVectorLoop::Ucopy(_Loop_vals_t* _First, _Loop_vals_t* _Last, _Loop_vals_t* _Ptr) {
  _Wrap_alloc<allocator<_Loop_vals_t> > _Alval(this->_Getal());
  typedef _Loop_vals_t* (*_Fn5)(_Loop_vals_t*, _Loop_vals_t*, _Loop_vals_t*, _Wrap_alloc<allocator<_Loop_vals_t> >&, _Nonscalar_ptr_iterator_tag);
  _Fn5 _Fn = (_Fn5)(&NSTL_Uninit_move_l<_Loop_vals_t*, _Loop_vals_t*, allocator<_Loop_vals_t>, _Loop_vals_t>);
  return (_Fn(_First, _Last, _Ptr, _Alval, _Ptr_cat(_First, _Ptr)));
}

// OFFSET: 0x00429E12
// FUNCTION: fn_01365
_Loop_vals_t* NSTLVectorLoop::Umove(_Loop_vals_t* _First, _Loop_vals_t* _Last, _Loop_vals_t* _Ptr) {
  _Wrap_alloc<allocator<_Loop_vals_t> > _Alval(this->_Getal());
  return NSTL_Uninit_move_l(_First, _Last, _Ptr, _Alval, (_Loop_vals_t*)0, _Ptr_cat(_First, _Ptr));
}

struct NSTLVectorUInt : vector<unsigned int> {
  unsigned int* Ucopy(_Vector_const_iterator<_Vector_val<_Simple_types<unsigned int> > > _First,
                      _Vector_const_iterator<_Vector_val<_Simple_types<unsigned int> > > _Last,
                      unsigned int* _Ptr);
};

// OFFSET: 0x00429DD2
// FUNCTION: fn_01363
unsigned int* NSTLVectorUInt::Ucopy(_Vector_const_iterator<_Vector_val<_Simple_types<unsigned int> > > _First,
                                    _Vector_const_iterator<_Vector_val<_Simple_types<unsigned int> > > _Last,
                                    unsigned int* _Ptr) {
  _Wrap_alloc<allocator<unsigned int> > _Alval(this->_Getal());
  return NSTL_Uninit_copy_u(_First, _Last, _Ptr, _Alval, _Ptr_cat(_First, _Ptr));
}

struct NSTLVectorGrp : vector<NSTLGrp> {
  NSTLGrp* Ucopy(_Vector_const_iterator<_Vector_val<_Simple_types<NSTLGrp> > > _First,
                 _Vector_const_iterator<_Vector_val<_Simple_types<NSTLGrp> > > _Last,
                 NSTLGrp* _Ptr);
};

// OFFSET: 0x00429DF2
// FUNCTION: fn_01364
NSTLGrp* NSTLVectorGrp::Ucopy(_Vector_const_iterator<_Vector_val<_Simple_types<NSTLGrp> > > _First,
                              _Vector_const_iterator<_Vector_val<_Simple_types<NSTLGrp> > > _Last,
                              NSTLGrp* _Ptr) {
  _Wrap_alloc<allocator<NSTLGrp> > _Alval(this->_Getal());
  return NSTL_Uninit_copy_g(_First, _Last, _Ptr, _Alval, _Ptr_cat(_First, _Ptr));
}

struct NSTLVectorSub : vector<sub_match<const char*> > {
  sub_match<const char*>* Umove(sub_match<const char*>* _First,
                                sub_match<const char*>* _Last,
                                sub_match<const char*>* _Ptr);
};

// OFFSET: 0x00429E34
// FUNCTION: fn_01366
sub_match<const char*>* NSTLVectorSub::Umove(sub_match<const char*>* _First,
                                             sub_match<const char*>* _Last,
                                             sub_match<const char*>* _Ptr) {
  _Wrap_alloc<allocator<sub_match<const char*> > > _Alval(this->_Getal());
  return NSTL_Uninit_move_s(_First, _Last, _Ptr, _Alval, (sub_match<const char*>*)0, _Ptr_cat(_First, _Ptr));
}

struct NSTLVectorChar : vector<char> {
  void Insert(const_iterator _Where,
              _String_iterator<_String_val<_Simple_types<char> > > _First,
              _String_iterator<_String_val<_Simple_types<char> > > _Last,
              forward_iterator_tag);
  iterator InsertRange(const_iterator _Where,
              _String_iterator<_String_val<_Simple_types<char> > > _First,
              _String_iterator<_String_val<_Simple_types<char> > > _Last);
};

// OFFSET: 0x0042939D
// FUNCTION: fn_01348
void NSTLVectorChar::Insert(const_iterator _Where,
                            _String_iterator<_String_val<_Simple_types<char> > > _First,
                            _String_iterator<_String_val<_Simple_types<char> > > _Last,
                            forward_iterator_tag) {
  size_type _Count = 0;
  _Distance(_First, _Last, _Count);
  if (_Count == 0)
    ;
  else if (_Unused_capacity() < _Count) {
    if (max_size() - size() < _Count)
      _Xlen();
    size_type _Capacity = _Grow_to(size() + _Count);
    pointer _Newvec = this->_Getal().allocate(_Capacity);
    pointer _Ptr = _Newvec;
    _TRY_BEGIN
    _Ptr = _Umove(this->_Myfirst, _VIPTR(_Where), _Newvec);
    _Ptr = _Ucopy(_First, _Last, _Ptr);
    _Umove(_VIPTR(_Where), this->_Mylast, _Ptr);
    _CATCH_ALL
    _Destroy(_Newvec, _Ptr);
    this->_Getal().deallocate(_Newvec, _Capacity);
    _RERAISE;
    _CATCH_END
    _Count += size();
    if (this->_Myfirst != pointer()) {
      _Destroy(this->_Myfirst, this->_Mylast);
      this->_Getal().deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
    }
    this->_Orphan_all();
    this->_Myend = _Newvec + _Capacity;
    this->_Mylast = _Newvec + _Count;
    this->_Myfirst = _Newvec;
  } else {
    _Ucopy(_First, _Last, this->_Mylast);
    _STD rotate(_VIPTR(_Where), this->_Mylast, this->_Mylast + _Count);
    this->_Mylast += _Count;
    _Orphan_range(_VIPTR(_Where), this->_Mylast);
  }
}

// OFFSET: 0x0042A142
// FUNCTION: fn_01381
NSTLVectorChar::iterator NSTLVectorChar::InsertRange(const_iterator _Where,
                                                     _String_iterator<_String_val<_Simple_types<char> > > _First,
                                                     _String_iterator<_String_val<_Simple_types<char> > > _Last) {
  size_type _Off = _VIPTR(_Where) - this->_Myfirst;
  Insert(_Where, _First, _Last, forward_iterator_tag());
  return (begin() + _Off);
}

typedef pair<const int, array<char, 2048> > NSTLMapValue;
typedef _Tree<_Tmap_traits<int, array<char, 2048>, less<int>, allocator<NSTLMapValue>, false> > NSTLMapTree;

struct NSTLMapTreeOps : NSTLMapTree {
  iterator _Insert_at(bool _Addleft, _Nodeptr _Wherenode, NSTLMapValue& _Val, _Nodeptr _Node);
  iterator _Insert_hint(const_iterator _Where, NSTLMapValue& _Val, _Nodeptr _Newnode);
  _Pairib _Insert_nohint(bool _Leftish, NSTLMapValue& _Val, _Nodeptr _Newnode);
};

// OFFSET: 0x00429492
// FUNCTION: fn_01349
NSTLMapTreeOps::iterator NSTLMapTreeOps::_Insert_at(bool _Addleft, _Nodeptr _Wherenode,
                                                    NSTLMapValue& _Val, _Nodeptr _Node) {
  if (max_size() - 1 <= this->_Mysize) {
    _Destroy_if_not_nil(_Node);
    _Xlength_error("map/set<T> too long");
  }
  _Nodeptr _Newnode = _Buynode_if_nil(_Node, _STD forward<NSTLMapValue&>(_Val));

  ++this->_Mysize;
  _Newnode->_Parent = _Wherenode;

  if (_Wherenode == this->_Myhead) {
    _Root() = _Newnode;
    _Lmost() = _Newnode;
    _Rmost() = _Newnode;
  } else if (_Addleft) {
    this->_Left(_Wherenode) = _Newnode;
    if (_Wherenode == _Lmost())
      _Lmost() = _Newnode;
  } else {
    this->_Right(_Wherenode) = _Newnode;
    if (_Wherenode == _Rmost())
      _Rmost() = _Newnode;
  }

  for (_Nodeptr _Pnode = _Newnode;
       this->_Color(this->_Parent(_Pnode)) == this->_Red; )
    if (this->_Parent(_Pnode) == this->_Left(this->_Parent(this->_Parent(_Pnode)))) {
      _Wherenode = this->_Right(this->_Parent(this->_Parent(_Pnode)));
      if (this->_Color(_Wherenode) == this->_Red) {
        this->_Color(this->_Parent(_Pnode)) = this->_Black;
        this->_Color(_Wherenode) = this->_Black;
        this->_Color(this->_Parent(this->_Parent(_Pnode))) = this->_Red;
        _Pnode = this->_Parent(this->_Parent(_Pnode));
      } else {
        if (_Pnode == this->_Right(this->_Parent(_Pnode))) {
          _Pnode = this->_Parent(_Pnode);
          _Lrotate(_Pnode);
        }
        this->_Color(this->_Parent(_Pnode)) = this->_Black;
        this->_Color(this->_Parent(this->_Parent(_Pnode))) = this->_Red;
        _Rrotate(this->_Parent(this->_Parent(_Pnode)));
      }
    } else {
      _Wherenode = this->_Left(this->_Parent(this->_Parent(_Pnode)));
      if (this->_Color(_Wherenode) == this->_Red) {
        this->_Color(this->_Parent(_Pnode)) = this->_Black;
        this->_Color(_Wherenode) = this->_Black;
        this->_Color(this->_Parent(this->_Parent(_Pnode))) = this->_Red;
        _Pnode = this->_Parent(this->_Parent(_Pnode));
      } else {
        if (_Pnode == this->_Left(this->_Parent(_Pnode))) {
          _Pnode = this->_Parent(_Pnode);
          _Rrotate(_Pnode);
        }
        this->_Color(this->_Parent(_Pnode)) = this->_Black;
        this->_Color(this->_Parent(this->_Parent(_Pnode))) = this->_Red;
        _Lrotate(this->_Parent(this->_Parent(_Pnode)));
      }
    }

  this->_Color(_Root()) = this->_Black;
  return (iterator(_Newnode, this));
}

// OFFSET: 0x004295B9
// FUNCTION: fn_01350
NSTLMapTreeOps::iterator NSTLMapTreeOps::_Insert_hint(const_iterator _Where,
                                                      NSTLMapValue& _Val, _Nodeptr _Newnode) {
  const_iterator _Next;
  bool _Leftish = false;

  _TRY_BEGIN

  if (size() == 0)
    return (_Insert_at(true, this->_Myhead, _STD forward<NSTLMapValue&>(_Val), _Newnode));
  else if (this->_Multi) {
    if (_Where == begin()) {
      if (!_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Mynode()), this->_Kfn(_Val)))
        return (_Insert_at(true, _Where._Mynode(), _STD forward<NSTLMapValue&>(_Val), _Newnode));
      _Leftish = true;
    } else if (_Where == end()) {
      if (!_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Rmost())))
        return (_Insert_at(false, _Rmost(), _STD forward<NSTLMapValue&>(_Val), _Newnode));
    } else if (!_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Mynode()), this->_Kfn(_Val))
               && !_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val),
                                  this->_Key((--(_Next = _Where))._Mynode()))) {
      if (this->_Isnil(this->_Right(_Next._Mynode())))
        return (_Insert_at(false, _Next._Mynode(), _STD forward<NSTLMapValue&>(_Val), _Newnode));
      else
        return (_Insert_at(true, _Where._Mynode(), _STD forward<NSTLMapValue&>(_Val), _Newnode));
    } else if (!_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Mynode()))
               && (++(_Next = _Where) == end()
                   || !_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Next._Mynode()), this->_Kfn(_Val)))) {
      if (this->_Isnil(this->_Right(_Where._Mynode())))
        return (_Insert_at(false, _Where._Mynode(), _STD forward<NSTLMapValue&>(_Val), _Newnode));
      else
        return (_Insert_at(true, _Next._Mynode(), _STD forward<NSTLMapValue&>(_Val), _Newnode));
    } else
      _Leftish = true;
  } else {
    if (_Where == begin()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Mynode())))
        return (_Insert_at(true, _Where._Mynode(), _STD forward<NSTLMapValue&>(_Val), _Newnode));
    } else if (_Where == end()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Rmost()), this->_Kfn(_Val)))
        return (_Insert_at(false, _Rmost(), _STD forward<NSTLMapValue&>(_Val), _Newnode));
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Mynode()))
               && _DEBUG_LT_PRED(this->_Getcomp(),
                                 this->_Key((--(_Next = _Where))._Mynode()), this->_Kfn(_Val))) {
      if (this->_Isnil(this->_Right(_Next._Mynode())))
        return (_Insert_at(false, _Next._Mynode(), _STD forward<NSTLMapValue&>(_Val), _Newnode));
      else
        return (_Insert_at(true, _Where._Mynode(), _STD forward<NSTLMapValue&>(_Val), _Newnode));
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Mynode()), this->_Kfn(_Val))
               && (++(_Next = _Where) == end()
                   || _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Next._Mynode())))) {
      if (this->_Isnil(this->_Right(_Where._Mynode())))
        return (_Insert_at(false, _Where._Mynode(), _STD forward<NSTLMapValue&>(_Val), _Newnode));
      else
        return (_Insert_at(true, _Next._Mynode(), _STD forward<NSTLMapValue&>(_Val), _Newnode));
    }
  }
  _CATCH_ALL
  _Destroy_if_not_nil(_Newnode);
  _RERAISE;
  _CATCH_END

  return (_Insert_nohint(_Leftish, _STD forward<NSTLMapValue&>(_Val), _Newnode).first);
}

// OFFSET: 0x004296DD
// FUNCTION: fn_01351
NSTLMapTreeOps::_Pairib NSTLMapTreeOps::_Insert_nohint(bool _Leftish,
                                                       NSTLMapValue& _Val, _Nodeptr _Newnode) {
  _TRY_BEGIN
  _Nodeptr _Trynode = _Root();
  _Nodeptr _Wherenode = this->_Myhead;
  bool _Addleft = true;

  while (!this->_Isnil(_Trynode)) {
    _Wherenode = _Trynode;
    if (_Leftish)
      _Addleft = !_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Trynode), this->_Kfn(_Val));
    else
      _Addleft = _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Trynode));
    _Trynode = _Addleft ? this->_Left(_Trynode) : this->_Right(_Trynode);
  }

  if (this->_Multi)
    return (_Pairib(_Insert_at(_Addleft, _Wherenode, _STD forward<NSTLMapValue&>(_Val), _Newnode), true));
  else {
    iterator _Where = iterator(_Wherenode, this);
    if (!_Addleft)
      ;
    else if (_Where == begin())
      return (_Pairib(_Insert_at(true, _Wherenode, _STD forward<NSTLMapValue&>(_Val), _Newnode), true));
    else
      --_Where;

    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Mynode()), this->_Kfn(_Val)))
      return (_Pairib(_Insert_at(_Addleft, _Wherenode, _STD forward<NSTLMapValue&>(_Val), _Newnode), true));
    else {
      _Destroy_if_not_nil(_Newnode);
      return (_Pairib(_Where, false));
    }
  }
  _CATCH_ALL
  _Destroy_if_not_nil(_Newnode);
  _RERAISE;
  _CATCH_END
}

struct NSTLMatcher {
  _Tgt_state_t<const char*> _Tgt_state;
  _Tgt_state_t<const char*> _Res;
  vector<_Loop_vals_t> _Loop_vals;
  const char* _Begin;
  const char* _End;
  const char* _First;
  _Root_node* _Rep;
  regex_constants::syntax_option_type _Sflags;
  regex_constants::match_flag_type _Mflags;
  bool _Matched;
  bool _Cap;
  int _Ncap;
  bool _Longest;
  const regex_traits<char>* _Traits;
  bool _Full;
  long _Max_complexity_count;
  long _Max_stack_count;
  NSTLMatcher(const char* _Pfirst, const char* _Plast, const regex_traits<char>& _Tr,
              _Root_node* _Re, int _Nx, regex_constants::syntax_option_type _Sf,
              regex_constants::match_flag_type _Mf);
  bool Match(match_results<const char*, allocator<sub_match<const char*> > >* _Matches, bool _Full_match);
};

// OFFSET: 0x0042A516
// FUNCTION: fn_01390
NSTLMatcher::NSTLMatcher(const char* _Pfirst, const char* _Plast, const regex_traits<char>& _Tr,
                         _Root_node* _Re, int _Nx, regex_constants::syntax_option_type _Sf,
                         regex_constants::match_flag_type _Mf)
  : _End(_Plast), _First(_Pfirst), _Rep(_Re), _Sflags(_Sf), _Mflags(_Mf),
    _Matched(false), _Ncap(_Nx),
    _Longest((_Re->_Flags & _Fl_longest) && !(_Mf & regex_constants::match_any)),
    _Traits(&_Tr) {
  _Loop_vals.resize(_Re->_Loops);
}

// OFFSET: 0x0042995F
// FUNCTION: fn_01355
bool NSTLMatcher::Match(match_results<const char*, allocator<sub_match<const char*> > >* _Matches, bool _Full_match) {
  _Begin = _First;
  _Tgt_state._Cur = _First;
  _Tgt_state._Grp_valid.resize(_Ncap);
  _Tgt_state._Grps.resize(_Ncap);
  _Cap = _Matches != 0;
  _Full = _Full_match;
  _Max_complexity_count = _REGEX_MAX_COMPLEXITY_COUNT;
  _Max_stack_count = _REGEX_MAX_STACK_COUNT;
  _Matched = false;
  if (reinterpret_cast<_Matcher<const char*, char, regex_traits<char>, const char*>*>(this)->_Match_pat(_Rep))
    ;
  else if ((_Mflags & regex_constants::_Match_partial) != 0 && _Tgt_state._Cur == _End && _First != _End) {
    _Res = _Tgt_state;
    _Matched = true;
  } else
    return (false);
  if (_Matches) {
    _Matches->_Resize(_Ncap);
    for (int _Idx = 0; _Idx < _Ncap; ++_Idx) {
      if (_Res._Grp_valid[_Idx]) {
        _Matches->_At(_Idx).matched = true;
        _Matches->_At(_Idx).first = _Res._Grps[_Idx]._Begin;
        _Matches->_At(_Idx).second = _Res._Grps[_Idx]._End;
      } else {
        _Matches->_At(_Idx).matched = false;
        _Matches->_At(_Idx).first = _End;
        _Matches->_At(_Idx).second = _End;
      }
    }
    _Matches->_Org = _Begin;
    _Matches->_Pfx().matched = true;
    _Matches->_Pfx().first = _Begin;
    _Matches->_Pfx().second = _Matches->_At(0).first;
    _Matches->_Sfx().matched = true;
    _Matches->_Sfx().first = _Matches->_At(0).second;
    _Matches->_Sfx().second = _End;
    _Matches->_Null().first = _End;
    _Matches->_Null().second = _End;
    _Matches->_Ready = true;
  }
  return (true);
}

struct NSTLParser {
  const char* _Pat;
  const char* _Begin;
  const char* _End;
  int _Grp_idx;
  int _Disj_count;
  vector<bool> _Finished_grps;
  NSTLBuilder _Nfa;
  const regex_traits<char>& _Traits;
  regex_constants::syntax_option_type _Flags;
  int _Val;
  char _Char;
  _Meta_type _Mchar;
  unsigned int _L_flags;
  NSTLParser(const regex_traits<char>& _Tr, const char* _Pfirst, const char* _Plast,
             regex_constants::syntax_option_type _Fx);
};

// OFFSET: 0x0042A642
// FUNCTION: fn_01393
NSTLParser::NSTLParser(const regex_traits<char>& _Tr, const char* _Pfirst, const char* _Plast,
                       regex_constants::syntax_option_type _Fx)
  : _Pat(_Pfirst), _Begin(_Pfirst), _End(_Plast), _Grp_idx(0), _Disj_count(0),
    _Finished_grps(0), _Nfa(_Tr, _Fx), _Traits(_Tr), _Flags(_Fx) {
  using namespace regex_constants;
  _L_flags = (_Flags & _Gmask) == ECMAScript || (_Flags & _Gmask) == 0 ? _ECMA_flags
    : (_Flags & _Gmask) == basic ? _Basic_flags
    : (_Flags & _Gmask) == extended ? _Extended_flags
    : (_Flags & _Gmask) == awk ? _Awk_flags
    : (_Flags & _Gmask) == grep ? _Grep_flags
    : (_Flags & _Gmask) == egrep ? _Egrep_flags
    : 0;
  if (_L_flags & _L_mtch_long)
    _Nfa._Root->_Flags |= _Fl_longest;
  reinterpret_cast<_Parser<const char*, char, regex_traits<char> >*>(this)->_Trans();
}

struct NSTLCollate : locale::facet {
  /* 0008 */ _Collvec _Coll;
  NSTLCollate(const _Locinfo& _Lobj, size_t _Refs);
};

// OFFSET: 0x0042A87A
// FUNCTION: fn_01400
NSTLCollate::NSTLCollate(const _Locinfo& _Lobj, size_t _Refs)
  : locale::facet(_Refs) {
  _Coll = _Lobj._Getcoll();
}
