/****************************************************************************
** Meta object code from reading C++ file 'modelmanager.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.4.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../modelmanager.h"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'modelmanager.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_ModelManager_t {
    uint offsetsAndSizes[36];
    char stringdata0[13];
    char stringdata1[14];
    char stringdata2[1];
    char stringdata3[17];
    char stringdata4[7];
    char stringdata5[12];
    char stringdata6[5];
    char stringdata7[20];
    char stringdata8[14];
    char stringdata9[13];
    char stringdata10[8];
    char stringdata11[6];
    char stringdata12[13];
    char stringdata13[10];
    char stringdata14[6];
    char stringdata15[14];
    char stringdata16[15];
    char stringdata17[9];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_ModelManager_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_ModelManager_t qt_meta_stringdata_ModelManager = {
    {
        QT_MOC_LITERAL(0, 12),  // "ModelManager"
        QT_MOC_LITERAL(13, 13),  // "modelsScanned"
        QT_MOC_LITERAL(27, 0),  // ""
        QT_MOC_LITERAL(28, 16),  // "QList<ModelInfo>"
        QT_MOC_LITERAL(45, 6),  // "models"
        QT_MOC_LITERAL(52, 11),  // "modelLoaded"
        QT_MOC_LITERAL(64, 4),  // "path"
        QT_MOC_LITERAL(69, 19),  // "scanDirectoryPublic"
        QT_MOC_LITERAL(89, 13),  // "modelUnloaded"
        QT_MOC_LITERAL(103, 12),  // "scanProgress"
        QT_MOC_LITERAL(116, 7),  // "current"
        QT_MOC_LITERAL(124, 5),  // "total"
        QT_MOC_LITERAL(130, 12),  // "scanComplete"
        QT_MOC_LITERAL(143, 9),  // "scanError"
        QT_MOC_LITERAL(153, 5),  // "error"
        QT_MOC_LITERAL(159, 13),  // "scanDirectory"
        QT_MOC_LITERAL(173, 14),  // "parseModelFile"
        QT_MOC_LITERAL(188, 8)   // "filePath"
    },
    "ModelManager",
    "modelsScanned",
    "",
    "QList<ModelInfo>",
    "models",
    "modelLoaded",
    "path",
    "scanDirectoryPublic",
    "modelUnloaded",
    "scanProgress",
    "current",
    "total",
    "scanComplete",
    "scanError",
    "error",
    "scanDirectory",
    "parseModelFile",
    "filePath"
};
#undef QT_MOC_LITERAL
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_ModelManager[] = {

 // content:
      10,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   68,    2, 0x06,    1 /* Public */,
       5,    1,   71,    2, 0x06,    3 /* Public */,
       7,    1,   74,    2, 0x06,    5 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       8,    0,   77,    2, 0x08,    7 /* Private */,
       9,    2,   78,    2, 0x08,    8 /* Private */,
      12,    0,   83,    2, 0x08,   11 /* Private */,
      13,    1,   84,    2, 0x08,   12 /* Private */,
      15,    1,   87,    2, 0x0a,   14 /* Public */,
      16,    1,   90,    2, 0x0a,   16 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, QMetaType::QString,    6,
    QMetaType::Void, QMetaType::QString,    6,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int, QMetaType::Int,   10,   11,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   14,
    QMetaType::Void, QMetaType::QString,    6,
    QMetaType::Void, QMetaType::QString,   17,

       0        // eod
};

Q_CONSTINIT const QMetaObject ModelManager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_ModelManager.offsetsAndSizes,
    qt_meta_data_ModelManager,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_ModelManager_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<ModelManager, std::true_type>,
        // method 'modelsScanned'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QList<ModelInfo> &, std::false_type>,
        // method 'modelLoaded'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'scanDirectoryPublic'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'modelUnloaded'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'scanProgress'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'scanComplete'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'scanError'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'scanDirectory'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'parseModelFile'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>
    >,
    nullptr
} };

void ModelManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ModelManager *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->modelsScanned((*reinterpret_cast< std::add_pointer_t<QList<ModelInfo>>>(_a[1]))); break;
        case 1: _t->modelLoaded((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->scanDirectoryPublic((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->modelUnloaded(); break;
        case 4: _t->scanProgress((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<int>>(_a[2]))); break;
        case 5: _t->scanComplete(); break;
        case 6: _t->scanError((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 7: _t->scanDirectory((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 8: _t->parseModelFile((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (ModelManager::*)(const QList<ModelInfo> & );
            if (_t _q_method = &ModelManager::modelsScanned; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (ModelManager::*)(const QString & );
            if (_t _q_method = &ModelManager::modelLoaded; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (ModelManager::*)(const QString & );
            if (_t _q_method = &ModelManager::scanDirectoryPublic; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject *ModelManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ModelManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ModelManager.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int ModelManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void ModelManager::modelsScanned(const QList<ModelInfo> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void ModelManager::modelLoaded(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void ModelManager::scanDirectoryPublic(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
