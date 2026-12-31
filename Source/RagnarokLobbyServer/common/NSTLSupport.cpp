#include <regex>
#include <string>
#include <vector>
#include <new>
#include <string.h>

using namespace std;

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

// OFFSET: 0x00428ECF
// FUNCTION: fn_01336
template<class _BidIt1, class _BidIt2, class _RxTraits>
_BidIt1 NSTL_Compare(_BidIt1 _Begin1, _BidIt1 _End1, _BidIt2 _Begin2, _BidIt2 _End2, const _RxTraits& _Traits, regex_constants::syntax_option_type _Sflags, bool _Partial) {
  _BidIt1 _Res = _End1;
  if (_Sflags & regex_constants::collate)
    _Res = _Cmp_chrange(_Begin1, _End1, _Begin2, _End2, _Cmp_collate<_RxTraits>(_Traits), _Partial);
  else if (_Sflags & regex_constants::icase)
    _Res = _Cmp_chrange(_Begin1, _End1, _Begin2, _End2, _Cmp_icase<_RxTraits>(_Traits), _Partial);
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
  for (; _First != _Last; ++_First, ++_Dest)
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
