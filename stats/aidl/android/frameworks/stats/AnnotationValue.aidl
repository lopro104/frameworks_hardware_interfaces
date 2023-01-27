//
// Copyright (C) 2023 The Android Open Source Project
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//
package android.frameworks.stats;

/*
 * Supported field types for this struct.
 */
@VintfStability
union AnnotationValue {
    boolean isUid;

    /**
     * Annotation ID constant to indicate logged atom event's timestamp should be truncated.
     */
    boolean truncateTimestamp;

    /**
     * Annotation ID constant for a state atom's primary field.
     */
    boolean primaryField;

    /**
     * Annotation ID constant for state atom's state field.
     */
    boolean exclusiveState;

    /**
     * Annotation ID constant to indicate the first UID in the attribution chain
     * is a primary field.
     */
    boolean primaryFieldFirstUid;

    /**
     * Annotation ID constant to indicate which state is default for the state atom.
     */
    int defaultState;

    /**
     * Annotation ID constant to signal that all states should be reset to the default state.
     */
    int triggerStateReset;

    /**
     * Annotation ID constant to indicate state changes need to account for nesting.
     * This should only be used with binary state atoms.
     */
    boolean stateNested;
}
