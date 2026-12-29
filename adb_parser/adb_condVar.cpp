/*
 *
 * Copyright (c) 2013-2021 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
 *
 * This software is available to you under a choice of one of two
 * licenses.  You may choose to be licensed under the terms of the GNU
 * General Public License (GPL) Version 2, available from the file
 * COPYING in the main directory of this source tree, or the
 * OpenIB.org BSD license below:
 *
 *     Redistribution and use in source and binary forms, with or
 *     without modification, are permitted provided that the following
 *     conditions are met:
 *
 *      - Redistributions of source code must retain the above
 *        copyright notice, this list of conditions and the following
 *        disclaimer.
 *
 *      - Redistributions in binary form must reproduce the above
 *        copyright notice, this list of conditions and the following
 *        disclaimer in the documentation and/or other materials
 *        provided with the distribution.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS
 * BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
 * ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 *  Version: $Id$
 *
 */

#include "adb_condVar.h"
#include "adb_exceptionHolder.h"
#include "adb_instance.h"

using namespace std;

u_int64_t pop_from_buf(const u_int8_t* buff, u_int32_t bit_offset, u_int32_t field_size);

template<typename T_OFFSET>
_AdbCondVar_impl<T_OFFSET>::_AdbCondVar_impl(string original_name) : _original_name(original_name)
{
}

template<typename T_OFFSET>
void _AdbCondVar_impl<T_OFFSET>::set_value(int value)
{
    this->_evaluated = true;
    this->_value = value;
}

template<typename T_OFFSET>
void _AdbCondVar_impl<T_OFFSET>::set_constant(int value)
{
    set_value(value);
    this->_constant = true;
}

template<typename T_OFFSET>
bool _AdbCondVar_impl<T_OFFSET>::is_evaluated() const
{
    return this->_evaluated;
}

template<typename T_OFFSET>
bool _AdbCondVar_impl<T_OFFSET>::is_name_modified() const
{
    return !this->_original_name.empty();
}
template<typename T_OFFSET>
void _AdbCondVar_impl<T_OFFSET>::set_instance(AdbLayoutTree* instance,
                                              const LayoutIndexPath& indices,
                                              uint32_t shared_levels)
{
    this->_instance = instance;
    this->_indices.clear();
    for (uint32_t level = 0; level < indices.size(); level++)
    {
        this->_indices.push_back(indices[level]);
    }
    this->_shared_levels = shared_levels;
}
template<typename T_OFFSET>
int _AdbCondVar_impl<T_OFFSET>::get_value() const
{
    return this->_value;
}
template<typename T_OFFSET>
const string& _AdbCondVar_impl<T_OFFSET>::get_original_name() const
{
    return this->_original_name;
}

template<typename T_OFFSET>
typename _AdbCondVar_impl<T_OFFSET>::AdbLayoutTree* _AdbCondVar_impl<T_OFFSET>::get_instance() const
{
    return this->_instance;
}
template<typename T_OFFSET>
void _AdbCondVar_impl<T_OFFSET>::evaluate(uint8_t* buffer, const LayoutIndexPath& context, T_OFFSET offset_shift)
{
    if (!this->_instance || this->_constant)
    {
        if (!is_evaluated())
        {
            throw AdbException("Variable has no instance and cannot be evaluated");
        }
        return;
    }
    LayoutIndexPath indices;
    for (uint32_t level = 0; level < this->_indices.size(); level++)
    {
        indices.push_back(level < this->_shared_levels && level < context.size() ? context[level] :
                                                                                   this->_indices[level]);
    }
    typename AdbLayoutTree::AdbLayoutItem variable(this->_instance, indices);
    set_value(static_cast<int>(pop_from_buf(buffer, variable.get_offset() + offset_shift, this->_instance->get_size())));
}
template class _AdbCondVar_impl<uint32_t>;
template class _AdbCondVar_impl<uint64_t>;
