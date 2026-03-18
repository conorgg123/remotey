/****************************************************************************
** Meta object code from reading C++ file 'gpuinfo.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../gpuinfo.h"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'gpuinfo.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.4.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
namespace {
struct qt_meta_stringdata_GpuInfoManager_t {
    uint offsetsAndSizes[24];
    char stringdata0[15];
    char stringdata1[13];
    char stringdata2[1];
    char stringdata3[15];
    char stringdata4[5];
    char stringdata5[15];
    char stringdata6[6];
    char stringdata7[8];
    char stringdata8[5];
    char stringdata9[15];
    char stringdata10[6];
    char stringdata11[15];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_GpuInfoManager_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_GpuInfoManager_t qt_meta_stringdata_GpuInfoManager = {
    {
        QT_MOC_LITERAL(0, 14),  // "GpuInfoManager"
        QT_MOC_LITERAL(15, 12),  // "gpusDetected"
        QT_MOC_LITERAL(28, 0),  // ""
        QT_MOC_LITERAL(29, 14),  // "QList<GpuInfo>"
        QT_MOC_LITERAL(44, 4),  // "gpus"
        QT_MOC_LITERAL(49, 14),  // "gpuInfoUpdated"
        QT_MOC_LITERAL(64, 5),  // "index"
        QT_MOC_LITERAL(70, 7),  // "GpuInfo"
        QT_MOC_LITERAL(78, 4),  // "info"
        QT_MOC_LITERAL(83, 14),  // "detectionError"
        QT_MOC_LITERAL(98, 5),  // "error"
        QT_MOC_LITERAL(104, 14)   // "refreshGpuInfo"
    },
    "GpuInfoManager",
    "gpusDetected",
    "",
    "QList<GpuInfo>",
    "gpus",
    "gpuInfoUpdated",
    "index",
    "GpuInfo",
    "info",
    "detectionError",
    "error",
    "refreshGpuInfo"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_GpuInfoManager[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   38,    2, 0x06,    1 /* Public */,
       5,    2,   41,    2, 0x06,    3 /* Public */,
       9,    1,   46,    2, 0x06,    6 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      11,    0,   49,    2, 0x08,    8 /* Private */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, QMetaType::Int, 0x80000000 | 7,    6,    8,
    QMetaType::Void, QMetaType::QString,   10,

 // slots: parameters
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject GpuInfoManager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_GpuInfoManager.offsetsAndSizes,
    qt_meta_data_GpuInfoManager,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_GpuInfoManager_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<GpuInfoManager, std::true_type>,
        // method 'gpusDetected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QList<GpuInfo> &, std::false_type>,
        // method 'gpuInfoUpdated'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const GpuInfo &, std::false_type>,
        // method 'detectionError'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'refreshGpuInfo'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void GpuInfoManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<GpuInfoManager *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->gpusDetected((*reinterpret_cast< std::add_pointer_t<QList<GpuInfo>>>(_a[1]))); break;
        case 1: _t->gpuInfoUpdated((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<GpuInfo>>(_a[2]))); break;
        case 2: _t->detectionError((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->refreshGpuInfo(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (GpuInfoManager::*)(const QList<GpuInfo> & );
            if (_t _q_method = &GpuInfoManager::gpusDetected; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (GpuInfoManager::*)(int , const GpuInfo & );
            if (_t _q_method = &GpuInfoManager::gpuInfoUpdated; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (GpuInfoManager::*)(const QString & );
            if (_t _q_method = &GpuInfoManager::detectionError; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject *GpuInfoManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *GpuInfoManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_GpuInfoManager.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int GpuInfoManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 4;
    }
    return _id;
}

// SIGNAL 0
void GpuInfoManager::gpusDetected(const QList<GpuInfo> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void GpuInfoManager::gpuInfoUpdated(int _t1, const GpuInfo & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void GpuInfoManager::detectionError(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
