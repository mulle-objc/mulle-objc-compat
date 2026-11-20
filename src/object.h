//
//  object.h
//  mulle-objc-compat
//
//  Copyright (c) 2018 Nat! - Mulle kybernetiK.
//  All rights reserved.
//
//
//  Redistribution and use in source and binary forms, with or without
//  modification, are permitted provided that the following conditions are met:
//
//  Redistributions of source code must retain the above copyright notice, this
//  list of conditions and the following disclaimer.
//
//  Redistributions in binary form must reproduce the above copyright notice,
//  this list of conditions and the following disclaimer in the documentation
//  and/or other materials provided with the distribution.
//
//  Neither the name of Mulle kybernetiK nor the names of its contributors
//  may be used to endorse or promote products derived from this software
//  without specific prior written permission.
//
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
//  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
//  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
//  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
//  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
//  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
//  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
//  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
//  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
//  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
//  POSSIBILITY OF SUCH DAMAGE.
//
#ifndef objc_mullecompat_object__h__
#define objc_mullecompat_object__h__

#include "include.h"

#include "class.h"


// convert objc_objectptr_t to id, callee must take ownership.
static inline id objc_retainedObject(void *pointer) { return (id) pointer; }

// convert objc_objectptr_t to id, without ownership transfer.
static inline id objc_unretainedObject(void *pointer) { return (id)pointer; }

// convert id to objc_objectptr_t, no ownership transfer.
static inline void *objc_unretainedPointer(id object) { return object; }


/*
 * id
 */
static inline Class    object_getClass( id obj)
{
   return( (Class) mulle_objc_object_get_isa( obj));
}


// not atomic in mulle-objc!
static inline Class   object_setClass( id obj, Class cls)
{
   Class   old;

   if( ! obj)
      return( Nil);

   old = (Class) __mulle_objc_object_get_isa( obj);
   _mulle_objc_object_set_isa( obj, (struct _mulle_objc_class *) cls);
   return( old);
}


static inline id   class_createInstance( Class cls, size_t extraBytes)
{
    return( (id) mulle_objc_infraclass_alloc_instance_extra( cls, extraBytes));
}


//
// assume that constructInstance is called for "malloced" space and that
// the user is responsible for clearing out the ivat space, we do have to
// init the meta space though
//
static inline id   objc_constructInstance( Class cls, void *bytes)
{
   void                             *obj;
   struct _mulle_objc_objectheader  *header;
   struct _mulle_objc_class         *_cls;

   if( ! cls)
      return( nil);

   _cls   = _mulle_objc_infraclass_as_class( cls);
   header = _mulle_objc_alloc_get_objectheader( bytes, _cls->headerextrasize);
   _mulle_objc_objectheader_init( header, _cls, _cls->headerextrasize, _mulle_objc_memory_is_not_zeroed);
   obj    = _mulle_objc_objectheader_get_object( header);
   return( obj);
}

//
// https://github.com/RetVal/objc-runtime/blob/1614b34b287a4a926ae6aa0c6e0e2e494c206599/runtime/objc-class-old.mm#L2368
//
static inline void   *objc_destructInstance( id obj)
{
   return( obj);
}

MULLE_OBJC_COMPAT_GLOBAL
id   object_copy( id obj, size_t size);


static inline id   object_dispose( id obj)
{
   objc_destructInstance( obj);
   mulle_objc_instance_free( (struct _mulle_objc_object *) obj);
   return( nil);
}


static inline char   *object_getClassName( id obj)
{
   return( (char *) class_getName( object_getClass( obj)));
}


static inline void   object_setIvar( id obj, Ivar ivar, id value)
{
   if( ! obj || ! ivar)
      return;

   _mulle_objc_object_set_pointervalue_for_ivar( obj, ivar, value);
}


static inline id    object_getIvar( id obj, Ivar ivar)
{
   if( ! obj || ! ivar)
      return( nil);

   return( _mulle_objc_object_get_pointervalue_for_ivar( obj, ivar));
}


static inline void  *object_getIndexedIvars( id obj)
{
   void        *extra;
   uintptr_t   ivars;

   extra = mulle_objc_object_get_extra( obj);
   ivars = ((uintptr_t) extra + (sizeof( void *) - 1)) & ~(sizeof( void *) - 1);
   return( (void *) ivars);
}


MULLE_OBJC_COMPAT_GLOBAL
Ivar  object_getInstanceVariable( id obj, char *name, void **outValue);

MULLE_OBJC_COMPAT_GLOBAL
Ivar  object_setInstanceVariable( id obj, char *name, void *value);


static inline Class   gdb_class_getClass( Class cls)
{
   char *s;

   s = _mulle_objc_class_get_name( (struct _mulle_objc_class *) cls);
   if( ! s || ! s[ 0])
      return( Nil);

   return( (Class) objc_getClass( s));  // differs in that it will do the callback
}


static inline Class   gdb_object_getClass( id obj)
{
   if( ! obj)
     return( Nil);
   return( gdb_class_getClass( (Class) _mulle_objc_object_get_isa( obj)));
}


MULLE_OBJC_COMPAT_GLOBAL
IMP   object_getMethodImplementation( id obj, SEL sel);

MULLE_OBJC_COMPAT_GLOBAL
IMP   object_getMethodImplementation_stret( id obj, SEL sel);

#endif
