#ifndef LEXKEIM_SOURCE_H
#define LEXKEIM_SOURCE_H


/*
 * Reads a source file into a dynamically allocated, null-terminated buffer.
 *
 * IF success: returns a pointer to the buffer.
 * The caller is responsible for freeing this buffer using free().
 * 
 * IF failure: releases all acquired resources and returns NULL.
 */
char *read_source_file(const char *filename);

#endif